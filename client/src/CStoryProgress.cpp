#include "stdafx.h"
#include "CStoryProgress.h"
#include "CCoopMission.h"
#include "COpCodeSync.h"
#include "CMissionMode.h"
#include "CMissionMirror.h"
#include "CConfigLoader.h"

int CStoryProgress::GetGlobalsEnd()
{
    // 02 00 | 01 | int32: the goto at the start of the main script
    const uint8_t* pSpace = reinterpret_cast<const uint8_t*>(CTheScripts::ScriptSpace);
    if (pSpace[0] != 0x02 || pSpace[1] != 0x00 || pSpace[2] != 0x01)
        return 0;

    const int end = *reinterpret_cast<const int*>(pSpace + 3);
    return (end > 8 && end < 200000) ? end : 0;
}

void CStoryProgress::OnMissionLaunched()
{
    ms_bTracking = false;
    ms_bPassed = false;

    if (!CCoopMission::IsScriptAuthority())
        return;

    const int end = GetGlobalsEnd();
    if (end == 0)
        return;

    ms_base.assign(reinterpret_cast<const uint8_t*>(CTheScripts::ScriptSpace),
        reinterpret_cast<const uint8_t*>(CTheScripts::ScriptSpace) + end);
    ms_baseBlips.clear();
    for (int offset = 8; offset + 4 <= end; offset += 4)
    {
        const int handle = *reinterpret_cast<const int*>(ms_base.data() + offset);
        if (ContactBlipIndex(handle) >= 0)
            ms_baseBlips.emplace_back(offset, handle);
    }
    ms_bTracking = true;
}

// A blip handle is the trace index with the trace's reuse counter in the high word (CRadar::GetNewUniqueBlipIndex,
// gta-reversed Radar.cpp), so small flags and counters never look like one; GetActualBlipArrayIndex also checks the counter.
int CStoryProgress::ContactBlipIndex(int handle)
{
    if (handle < 0x10000)
        return -1;
    const int index = CRadar::GetActualBlipArrayIndex(handle);
    if (index < 0)
        return -1;
    const auto type = CRadar::ms_RadarTrace[index].m_nBlipType;
    return (type == BLIP_COORD || type == BLIP_CONTACTPOINT) ? index : -1;
}

// story-contact-blips (authority): the contact blips in global vars that the passed mission removed or replaced (its
// passed block: INTRO1 REMOVE_BLIP intro_contact_blip and the save house icon, intro1.sc:2446-2454), and the ones it made
void CStoryProgress::CollectBlips(Packets::Scripts::StoryProgressSync& packet)
{
    if (!CConfigLoader::ms_bStoryContactBlips)
        return;
    const uint8_t* pSpace = reinterpret_cast<const uint8_t*>(CTheScripts::ScriptSpace);
    const int end = static_cast<int>(ms_base.size());
    auto add = [&packet](int offset, int index) {
        if (packet.blipCount >= Packets::Scripts::StoryProgressSync::MAX_BLIPS)
            return;
        auto& blip = packet.blips[packet.blipCount++];
        blip = {};
        blip.offset = offset;
        if (index < 0)
            return;
        const tRadarTrace& trace = CRadar::ms_RadarTrace[index];
        blip.bAdded = true;
        blip.type = static_cast<uint8_t>(trace.m_nBlipType);
        blip.sprite = static_cast<uint8_t>(trace.m_nRadarSprite);
        blip.display = static_cast<uint8_t>(trace.m_nBlipDisplay);
        blip.bShortRange = trace.m_bShortRange != 0;
        blip.colour = trace.m_nColour;
        blip.pos = trace.m_vecPos;
    };

    for (const auto& [offset, handle] : ms_baseBlips)
    {
        const int current = *reinterpret_cast<const int*>(pSpace + offset);
        if (current == handle && ContactBlipIndex(handle) >= 0)
            continue;
        add(offset, ContactBlipIndex(current));
    }
    for (int offset = 8; offset + 4 <= end; offset += 4)
    {
        const int current = *reinterpret_cast<const int*>(pSpace + offset);
        if (current == *reinterpret_cast<const int*>(ms_base.data() + offset))
            continue;
        const int index = ContactBlipIndex(current);
        if (index >= 0 && std::none_of(ms_baseBlips.begin(), ms_baseBlips.end(),
                              [offset](const auto& base) { return base.first == offset; }))
            add(offset, index);
    }
}

void CStoryProgress::OnMissionPassed()
{
    if (ms_bTracking)
        ms_bPassed = true;
}

void CStoryProgress::OnMissionEnded()
{
    const bool bSend = ms_bTracking && ms_bPassed && CCoopMission::IsScriptAuthority() && CNetwork::m_bAuthenticated;
    ms_bTracking = false;
    ms_bPassed = false;

    if (!bSend)
        return;

    const uint8_t* pSpace = reinterpret_cast<const uint8_t*>(CTheScripts::ScriptSpace);
    const int end = static_cast<int>(ms_base.size());

    Packets::Scripts::StoryProgressSync packet{};
    // the blips go with the first part, next to the counters they belong to
    CollectBlips(packet);
    for (int offset = 8; offset + 4 <= end; offset += 4)
    {
        const uint32_t oldValue = *reinterpret_cast<const uint32_t*>(ms_base.data() + offset);
        const uint32_t newValue = *reinterpret_cast<const uint32_t*>(pSpace + offset);

        // only flags and counters: handles, floats and timers are different on every client
        if (oldValue == newValue || oldValue > 255 || newValue > 255)
            continue;

        if (offset == static_cast<int>(CTheScripts::OnAMissionFlag))
            continue;

        packet.entries[packet.count].offset = offset;
        packet.entries[packet.count].oldValue = static_cast<uint8_t>(oldValue);
        packet.entries[packet.count].newValue = static_cast<uint8_t>(newValue);

        if (++packet.count == Packets::Scripts::StoryProgressSync::MAX_ENTRIES)
        {
            GetPacketFactory().Send(packet);
            packet = Packets::Scripts::StoryProgressSync{};
        }
    }

    if (packet.count > 0 || packet.blipCount > 0)
        GetPacketFactory().Send(packet);

    ms_base.clear();
    ms_baseBlips.clear();
}

// story-contact-blips (receiver): the same var of this game gets the same blip change, so the contact the mission
// removed on the authority does not stay here with its marker (testeo 15-11: CJ's icon and red marker after Big Smoke)
void CStoryProgress::ApplyBlips(const Packets::Scripts::StoryProgressSync& packet)
{
    const int end = GetGlobalsEnd();
    for (int i = 0; i < packet.blipCount && i < Packets::Scripts::StoryProgressSync::MAX_BLIPS; i++)
    {
        const auto& blip = packet.blips[i];
        if (blip.offset < 8 || blip.offset + 4 > end)
            continue;
        int& handle = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[blip.offset]);
        if (ContactBlipIndex(handle) >= 0)
            CRadar::ClearBlip(handle);
        if (blip.bAdded)
        {
            handle = CRadar::SetCoordBlip(static_cast<eBlipType>(blip.type), CVector(blip.pos.x, blip.pos.y, blip.pos.z),
                blip.colour, static_cast<eBlipDisplay>(blip.display), nullptr);
            if (blip.sprite != 0)
                CRadar::SetBlipSprite(handle, blip.sprite);
            const int index = CRadar::GetActualBlipArrayIndex(handle);
            if (index >= 0)
                CRadar::ms_RadarTrace[index].m_bShortRange = blip.bShortRange;
        }
        CMissionMirror::LogEventf("story-contact-blip offset=%d %s sprite=%u pos=%.1f,%.1f", blip.offset,
            blip.bAdded ? "added" : "removed", blip.sprite, blip.pos.x, blip.pos.y);
    }
}

void CStoryProgress::Apply(const Packets::Scripts::StoryProgressSync& packet)
{
    // a player that plays alone does not share the progress of the others' missions, and the authority sent it
    if (CCoopMission::IsScriptAuthority() || CMissionMode::IsIndividual() || COpCodeSync::IsLocalMissionRunning())
        return;

    const int end = GetGlobalsEnd();
    int applied = 0;
    for (int i = 0; i < packet.count; i++)
    {
        const auto& entry = packet.entries[i];
        if (entry.offset < 8 || entry.offset + 4 > end || entry.offset == static_cast<int>(CTheScripts::OnAMissionFlag))
            continue;

        uint32_t& current = *reinterpret_cast<uint32_t*>(&CTheScripts::ScriptSpace[entry.offset]);
        if (current != entry.oldValue)
            continue;

        current = entry.newValue;
        ++applied;
    }

    // only a player who was at the same point of the story (one of his counters moved) gets the blips
    if (applied > 0)
        ApplyBlips(packet);

    if (applied > 0)
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Progreso de la historia actualizado (" + std::to_string(applied) + ").");
}
