#include "stdafx.h"
#include "CNetworkStaticBlip.h"
#include "CEntryExit.h"
#include <CEntryExitManager.h>
#include "CMirrorBlips.h"
#include "CMissionMirror.h"
#include "CCoopMission.h"
#include "CMissionSyncRules.h"

// main.scm globals (CustomVariables.ini index * 4)
static constexpr int INTRO_COUNTER = 1792;    // $flag_intro_mission_counter (448)
static constexpr int INTRO_BLIP = 1756;       // $intro_contact_blip (439)
static constexpr int RYDER_BLIP_ICON = 1772;  // $ryder_blip_icon (443)
static constexpr int INTRO_XYZ = 1836;        // $introX/Y/Z (459)
static constexpr int RYDER_XYZ = 1860;        // $ryderX/Y/Z (465)

void CNetworkStaticBlip::SetIntroCounter(int value)
{
    int& counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[INTRO_COUNTER]);
    int& handle = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[INTRO_BLIP]);
    if (CRadar::GetActualBlipArrayIndex(handle) != -1)
        CRadar::ClearBlip(handle);
    if (value == 1)
    {
        // what INTROST does when Big Smoke is passed: Ryder's icon in the same variable
        const float* ryder = reinterpret_cast<const float*>(&CTheScripts::ScriptSpace[RYDER_XYZ]);
        handle = CRadar::SetCoordBlip(BLIP_CONTACTPOINT, CVector(ryder[0], ryder[1], ryder[2]), 0, BLIP_DISPLAY_BOTH, nullptr);
        CRadar::SetBlipSprite(handle, *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[RYDER_BLIP_ICON]));
    }
    CMissionMirror::LogEventf("intro-follow-host counter from=%d to=%d", counter, value);
    counter = value;  // at 2 INT terminates itself and its marker goes
}

// INT, INTRO1 and INTRO2 ran on the host only: here INT kept the CJ blip and its red marker (testeo 13-11). The host's
// contacts tell how far he is: a blip at introX = 0, at ryderX = 1, neither = 2
static void FollowHostIntro(const Packets::Blips::StaticBlipsSnapshot& packet)
{
    if (!CConfigLoader::ms_bIntroFollowHost || CCoopMission::IsScriptAuthority() || CMissionMirror::GetRunningMissionId() >= 0 ||
        *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1636]) != 0)
        return;
    const int counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[INTRO_COUNTER]);
    const float* intro = reinterpret_cast<const float*>(&CTheScripts::ScriptSpace[INTRO_XYZ]);
    // story-contact-blips: past Big Smoke the CJ contact never stays at introX (INTRO1's passed block removes it,
    // intro1.sc:2454; INTROST later puts Ryder's in the same var). A save of a guest who passed it in coop before the
    // blips travelled kept it with its red marker (testeo 15-11): it goes
    if (CConfigLoader::ms_bStoryContactBlips && counter >= 1)
    {
        int& handle = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[INTRO_BLIP]);
        const int index = CRadar::GetActualBlipArrayIndex(handle);
        if (index >= 0 && fabsf(CRadar::ms_RadarTrace[index].m_vecPos.x - intro[0]) < 3.0f &&
            fabsf(CRadar::ms_RadarTrace[index].m_vecPos.y - intro[1]) < 3.0f)
        {
            CRadar::ClearBlip(handle);
            CMissionMirror::LogEventf("story-contact-blip intro-stale counter=%d removed", counter);
        }
    }
    if (counter < 0 || counter >= 2)
        return;
    const float* ryder = reinterpret_cast<const float*>(&CTheScripts::ScriptSpace[RYDER_XYZ]);
    bool atIntro = false, atRyder = false, anyContact = false;
    // inside INTRO1/INTRO2 the host's mission clears its own contact blip: he would look past Ryder (testeo 14-11, the
    // guest's INT terminated at 2 and Ryder's marker never asked again). A coop mission or any mission blip of his: wait
    static DWORD stableSince = 0;
    static int lastSeen = -1;
    if (CCoopMission::IsRunning())
    {
        lastSeen = -1;
        return;
    }
    for (size_t i = 0; i < packet.countBlips; i++)
    {
        if (packet.blips[i].missionBlip)
        {
            lastSeen = -1;
            return;
        }
    }
    for (size_t i = 0; i < packet.countBlips; i++)
    {
        const auto& blip = packet.blips[i];
        if (blip.missionBlip || blip.type)
            continue;
        anyContact = true;
        atIntro |= fabsf(blip.position.x - intro[0]) < 3.0f && fabsf(blip.position.y - intro[1]) < 3.0f;
        atRyder |= fabsf(blip.position.x - ryder[0]) < 3.0f && fabsf(blip.position.y - ryder[1]) < 3.0f;
    }
    const int hostCounter = atIntro ? 0 : atRyder ? 1 : 2;
    if (!anyContact || hostCounter <= counter)
    {
        lastSeen = -1;
        return;
    }
    // the same reading for 10 s: a mission start or end in between changes the blips for a moment
    const DWORD now = GetTickCount();
    if (hostCounter != lastSeen)
    {
        lastSeen = hostCounter;
        stableSince = now;
        return;
    }
    if (now - stableSince < 10000)
        return;
    if (CNetworkStaticBlip::ms_nIntroOwnCounter < 0)
        CNetworkStaticBlip::ms_nIntroOwnCounter = counter;
    CNetworkStaticBlip::ms_nIntroCopiedCounter = hostCounter;
    CNetworkStaticBlip::SetIntroCounter(hostCounter);
}

void CNetworkStaticBlip::Create(const Packets::Blips::StaticBlipsSnapshot& packet)
{
    FollowHostIntro(packet);
    if (CConfigLoader::ms_bOwnStaticBlips && CConfigLoader::ms_bVanillaScripts)
    {
        // every game runs its own main.scm: its contacts and blips are its own progress (the host may have loaded
        // another save). Only the host's synced mission blips come, replacing the ones of the previous snapshot
        for (int handle : ms_aSnapshotHandles)
            CRadar::ClearBlip(handle);
        ms_aSnapshotHandles.clear();
        for (size_t i = 0; i < packet.countBlips; i++)
        {
            const Packets::Blips::_StaticBlipPayload& blipState = packet.blips[i];
            if (!blipState.missionBlip)
                continue;
            const int blip = CRadar::SetCoordBlip(
                static_cast<eBlipType>(blipState.type ? eBlipType::BLIP_COORD : eBlipType::BLIP_CONTACTPOINT),
                blipState.position, 0, static_cast<eBlipDisplay>(blipState.display), nullptr);
            const auto index = CRadar::GetActualBlipArrayIndex(blip);
            if (index == -1)
                continue;
            CRadar::SetBlipSprite(blip, blipState.sprite);
            MarkMissionBlip(index, false);
            auto& trace = CRadar::ms_RadarTrace[index];
            trace.m_bShortRange = blipState.shortRange;
            trace.m_bFriendly = blipState.friendly;
            trace.m_nCoordBlipAppearance = blipState.coordBlipAppearance;
            trace.m_nBlipSize = blipState.size;
            trace.m_nColour = blipState.color;
            ms_aSnapshotHandles.push_back(blip);
        }
        return;
    }

    for (int i = 0; i < MAX_RADAR_TRACES; i++)
    {
        auto& trace = CRadar::ms_RadarTrace[i];

        if (!trace.m_bInUse)
        {
            MarkMissionBlip(i, false);
            continue;
        }

        // a blip of the local player's own mission is not part of the world snapshot: keep it
        if (CConfigLoader::ms_bCoopSideMissions && IsMissionBlip(i))
            continue;

        // a blip of the authority's mission that the mission mirror layer made stays (M2, M-D1)
        if (CMirrorBlips::IsMirrorTrace(i))
            continue;

        if ((trace.m_nBlipType == BLIP_CONTACTPOINT || trace.m_nBlipType == BLIP_COORD) &&
            IsAllowedSyncingRadarSprite(static_cast<eRadarSprite>(trace.m_nRadarSprite)))
        {
            CRadar::ClearActualBlip(i);
        }
    }

    for (size_t i = 0; i < packet.countBlips; i++)
    {
        const Packets::Blips::_StaticBlipPayload& blipState = packet.blips[i];

        assert(IsAllowedSyncingRadarSprite(static_cast<eRadarSprite>(blipState.sprite)));

        // CChat::AddMessage("CNetworkMissionMarker::Create({%.2f %.2f %.2f}, %d, %d)", position.x, position.y,
        // position.z, sprite, display);

        int blip = CRadar::SetCoordBlip(
            static_cast<eBlipType>(blipState.type ? eBlipType::BLIP_COORD : eBlipType::BLIP_CONTACTPOINT),
            blipState.position, 0, static_cast<eBlipDisplay>(blipState.display), nullptr);
        CRadar::SetBlipSprite(blip, blipState.sprite);
        CRadar::ChangeBlipDisplay(blip, static_cast<eBlipDisplay>(blipState.display));

        if (const auto index = CRadar::GetActualBlipArrayIndex(blip); index != -1)
        {
            // this blip comes from the world snapshot, so the slot is not a mission one anymore
            MarkMissionBlip(index, false);

            CRadar::ms_RadarTrace[index].m_bShortRange = blipState.shortRange;
            CRadar::ms_RadarTrace[index].m_bFriendly = blipState.friendly;
            CRadar::ms_RadarTrace[index].m_nCoordBlipAppearance = blipState.coordBlipAppearance;
            CRadar::ms_RadarTrace[index].m_nBlipSize = blipState.size;
            CRadar::ms_RadarTrace[index].m_nColour = blipState.color;
        }
    }
}

void CNetworkStaticBlip::Send()
{
    Packets::Blips::StaticBlipsSnapshot packet{};
    packet.countBlips = 0;
    for (int i = 0; i < MAX_RADAR_TRACES; i++)
    {
        auto& trace = CRadar::ms_RadarTrace[i];

        if (!trace.m_bInUse)
        {
            MarkMissionBlip(i, false);
            continue;
        }

        // blips of a mission script belong to one player's mission, not to the world: they never travel in the snapshot
        if (CConfigLoader::ms_bCoopSideMissions && IsMissionBlip(i))
            continue;

        if ((trace.m_nBlipType != eBlipType::BLIP_CONTACTPOINT && trace.m_nBlipType != eBlipType::BLIP_COORD) ||
            !IsAllowedSyncingRadarSprite(static_cast<eRadarSprite>(trace.m_nRadarSprite)))
        {
            continue;
        }

        // a blip of the authority's mission goes through the mission mirror layer instead (M2, M-D1)
        if (CMirrorBlips::IsOwnedTrace(i))
            continue;

        Packets::Blips::_StaticBlipPayload& blipState = packet.blips[packet.countBlips];

        if (trace.m_pEntryExit)
        {
            auto& rect = trace.m_pEntryExit->m_recEntrance;
            blipState.position = CVector(
                (rect.right + rect.left) * 0.5f, (rect.bottom + rect.top) * 0.5f, trace.m_pEntryExit->m_fEntranceZ);
        }
        else
        {
            blipState.position = trace.m_vecPos;
        }

        blipState.display = trace.m_nBlipDisplay;
        blipState.sprite = trace.m_nRadarSprite;
        blipState.type = trace.m_nBlipType == eBlipType::BLIP_COORD;
        blipState.missionBlip = IsSyncedMissionBlip(i);
        blipState.shortRange = trace.m_bShortRange;
        blipState.friendly = trace.m_bFriendly;
        blipState.coordBlipAppearance = trace.m_nCoordBlipAppearance;
        blipState.size = trace.m_nBlipSize;
        blipState.color = trace.m_nColour;

        ++packet.countBlips;
    }
    GetPacketFactory().Send(packet);
}
