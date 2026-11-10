#include "stdafx.h"
#include "CHomeInvasion.h"
#include "CCoopMission.h"
#include "CMissionMode.h"
#include "CMissionMirror.h"
#include "COpCodeSync.h"
#include "Commands/CommandHooks.h"
#include "network/packets/home_invasion.h"
#include <CUserDisplay.h>
#include <algorithm>
#include <cmath>
#include <map>

// Adapted from Karimov-Akbar/sa-coop Missions.cpp (MIT): mission look and UpdateOwnNoise.
// gta-reversed: PedClothesDesc::GetIsWearingBalaclava, CClothes::RebuildPlayer,
// CPlayerPed::ProcessAnimGroups and COnscreenTimer::AddCounter/ClearCounter.
namespace
{
using P = Packets::Scripts::HomeInvasion;
constexpr uint32_t noiseVar = 26820;
P session;
CRunningScript* active = nullptr;
uint32_t nextEpoch = 0, inputSequence = 0;
DWORD announced = 0, heard = 0, sent = 0, lastFrame = 0;
float noise = 0.0f;
bool ownLook = false, ownCounter = false;
uint32_t ownModel = 0, ownTexture = 0;
int dressedPed = -1;
struct Input { uint32_t sequence = 0; DWORD at = 0; bool loud = false; };
std::map<playerid_t, Input> inputs;

// Local commands must not replace the captured parameters of a mission opcode.
struct NativeScope
{
    int params[32]; OpcodeParameter buffer[NUM_SYNCED_PARAMS]; bool network;
    NativeScope() : network(COpCodeSync::bProcessingNetworkOpcode)
    {
        memcpy(params, ScriptParams, sizeof(params));
        memcpy(buffer, COpCodeSync::scriptParamsBuffer, sizeof(buffer));
        COpCodeSync::BeginLocalCommands();
        COpCodeSync::bProcessingNetworkOpcode = true;
    }
    ~NativeScope()
    {
        memcpy(ScriptParams, params, sizeof(params));
        memcpy(COpCodeSync::scriptParamsBuffer, buffer, sizeof(buffer));
        COpCodeSync::bProcessingNetworkOpcode = network;
        COpCodeSync::EndLocalCommands();
    }
};
bool Enabled()
{
    return CConfigLoader::ms_bCoopHomeInvasion && CConfigLoader::ms_bVanillaScripts &&
        CNetwork::m_bAuthenticated && !CMissionMode::IsIndividual() &&
        !CCoopMission::IsLocalIndividualMission() && !CCoopMission::HasLocalLeft();
}
bool Eligible(CNetworkPlayer* p)
{
    return p && !p->m_bIndividualMode && !p->m_bDead && p->m_pPed &&
        p->m_pPed->IsVTableValid() && p->m_pPed->m_fHealth > 0 &&
        CCoopMission::ShouldIncludeNetworkPlayer(p);
}
bool Owner(CNetworkPlayer* p)
{
    return p && (CCoopMission::IsRunning() ? p->m_playerId == CCoopMission::GetOwnerId() : p->m_bIsHost);
}
bool GuestSession()
{
    auto owner = CNetworkPlayerManager::GetPlayer(session.owner);
    return Enabled() && !CCoopMission::IsScriptAuthority() && !COpCodeSync::IsLocalMissionRunning() &&
        session.active && session.epoch && GetTickCount() - heard < 1500 &&
        Owner(owner) && Eligible(owner) && owner->m_nRunningMission == 24;
}
CPedClothesDesc* Clothes()
{
    auto me = FindPlayerPed(0);
    return me && me->m_pPlayerData ? me->m_pPlayerData->m_pPedClothesDesc : nullptr;
}
uint32_t MaskKey() { return CKeyGen::GetUppercaseKey("BALACLAVA"); }
void Dress(bool on)
{
    auto me = FindPlayerPed(0);
    auto clothes = Clothes();
    if (!me || !clothes || !me->m_pRwClump) return;
    if (ownLook && CPools::GetPedRef(me) != dressedPed)
        ownLook = false; // A replacement player has its own saved profile.
    if (on)
    {
        if (ownLook || me->m_nPedFlags.bInVehicle || !me->IsAlive()) return;
        if (clothes->m_anModelKeys[9] == MaskKey()) return;
        ownModel = clothes->m_anModelKeys[9]; ownTexture = clothes->m_anTextureKeys[17];
        dressedPed = CPools::GetPedRef(me); ownLook = true;
        clothes->SetTextureAndModel("BALACLAVA", "BALACLAVA", 17);
    }
    else
    {
        if (!ownLook) return;
        // Do not overwrite a later wardrobe/load change that replaced our mask.
        if (clothes->m_anModelKeys[9] == MaskKey()) clothes->m_anModelKeys[9] = ownModel;
        if (clothes->m_anTextureKeys[17] == MaskKey()) clothes->m_anTextureKeys[17] = ownTexture;
        ownLook = false;
    }
    CClothes::RebuildPlayer(me, false);
    CMissionMirror::LogEventf("home-invasion mask=%d", on);
}
void Counter(bool on)
{
    auto& timer = CUserDisplay::OnscnTimer;
    if (!on)
    {
        if (ownCounter) timer.ClearCounter(noiseVar);
        ownCounter = false;
        return;
    }
    for (auto& c : timer.m_aCounters)
        if (c.m_nVarId == noiseVar) { ownCounter = true; return; }
    for (unsigned short i = 0; i < 4; ++i)
        if (!timer.m_aCounters[i].m_nVarId)
        {
            char key[] = "GUNS1_5";
            timer.AddCounter(noiseVar, 1, key, i);
            timer.m_aCounters[i].m_bFlashWhenFirstDisplayed = false;
            ownCounter = true;
            return;
        }
}
void CleanGuest()
{
    Dress(false); Counter(false); noise = 0.0f;
}
void EndOwner()
{
    if (active && session.epoch && CNetwork::m_bAuthenticated)
    {
        session.active = false; ++session.sequence;
        GetPacketFactory().Send(session);
    }
    active = nullptr; inputs.clear();
}
bool Original(CRunningScript* s)
{
    if (!s || !s->m_bIsMission || _strnicmp(s->m_szName, "guns1", 8) ||
        s->m_pBaseIP != reinterpret_cast<uint8_t*>(0xA7A6A0) || !COpCodeSync::IsScriptSynced(s)) return false;
    uint32_t hash = 2166136261u;
    for (uint32_t i = 0; i < 41159; ++i) hash = (hash ^ s->m_pBaseIP[i]) * 16777619u;
    return hash == 0xDA1FBDD4;
}
bool House(CPed* me)
{
    if (!me || me->m_nAreaCode != 8) return false;
    auto pos = me->GetPosition();
    return pos.x > 2750 && pos.x < 2860 && pos.y > -1220 && pos.y < -1100 && pos.z > 980 && pos.z < 1080;
}
bool HouseStage()
{
    auto locals = CTheScripts::LocalVariablesForCurrentMission;
    return locals[51].iParam == 6 && locals[96].iParam == 0;
}
}

bool CHomeInvasion::OwnsNoise() { return GuestSession(); }

void CHomeInvasion::StripMissionLook(CPedClothesDesc& clothes)
{
    auto me = FindPlayerPed(0);
    if (!ownLook || !me || CPools::GetPedRef(me) != dressedPed) return;
    if (clothes.m_anModelKeys[9] == MaskKey()) clothes.m_anModelKeys[9] = ownModel;
    if (clothes.m_anTextureKeys[17] == MaskKey()) clothes.m_anTextureKeys[17] = ownTexture;
}


void CHomeInvasion::OnCommandStart(CRunningScript* s, uint16_t op)
{
    if (s && s->m_bIsMission && op == 0x03A4 && !COpCodeSync::bProcessingNetworkOpcode)
        EndOwner(); // SCRIPT_NAME also runs when the same slot is reused on retry.
}
void CHomeInvasion::OnCommandExecuted(CRunningScript* s, uint16_t op)
{
    if (!Enabled() || COpCodeSync::bProcessingNetworkOpcode || !CCoopMission::IsScriptAuthority() ||
        !active || s != active || op != 0x0090 || !HouseStage() ||
        CommandHooks::GetCurrentCommandIP() != s->m_pBaseIP + 0xBAD5A - 0xB69A0) return;
    // GUNS1 just converted 167@ to $26820; its native check follows at BAD66.
    for (const auto& [id, input] : inputs)
    {
        auto player = CNetworkPlayerManager::GetPlayer(id);
        if (input.loud && GetTickCount() - input.at < 600 && Eligible(player) && House(player->m_pPed))
        {
            *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[noiseVar]) = 100;
            break;
        }
    }
}
void CHomeInvasion::Process()
{
    auto me = FindPlayerPed(0);
    if (!Enabled() || !me || !me->IsAlive())
    {
        EndOwner(); CleanGuest();
        if (!CNetwork::m_bAuthenticated) session = P{};
        return;
    }
    const DWORD now = GetTickCount();
    if (CCoopMission::IsScriptAuthority())
    {
        CleanGuest();
        CRunningScript* mission = nullptr;
        for (auto s = CTheScripts::pActiveScripts; s; s = s->m_pNext)
            if (s->m_bIsMission && !_strnicmp(s->m_szName, "guns1", 8)) { mission = s; break; }
        if (mission != active)
        {
            EndOwner();
            if (!Original(mission)) return;
            active = mission;
            session = P{}; session.snapshot = true; session.active = true;
            session.owner = CNetworkPlayerManager::m_localPlayerId;
            session.epoch = ++nextEpoch;
            if (!session.epoch) session.epoch = ++nextEpoch;
            announced = now - 200;
        }
        if (!active) return;
        if (now - announced >= 200)
        {
            announced = now;
            session.mask = Clothes() && Clothes()->m_anModelKeys[9] == MaskKey();
            session.house = HouseStage();
            ++session.sequence;
            GetPacketFactory().Send(session);
        }
        return;
    }
    if (!GuestSession()) { CleanGuest(); return; }
    Dress(session.mask);
    const bool inside = session.house && House(me);
    Counter(inside);
    // Once per game frame; use the original frame-based decay, including at low FPS.
    if (lastFrame != CTimer::m_snTimeInMilliseconds)
    {
        lastFrame = CTimer::m_snTimeInMilliseconds;
        if (inside)
        {
            NativeScope scope;
            float level = 0;
            auto pos = me->GetPosition();
            plugin::Command<Commands::GET_SOUND_LEVEL_AT_COORDS>(-1, pos.x, pos.y, pos.z, &level);
            level = std::isfinite(level) ? level * 1.6f : 0.0f;
            if (level > 20) noise += level - 20;
            noise = std::min(noise * 0.99f, 1000.0f);
        }
        else noise = 0;
    }
    *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[noiseVar]) = std::clamp(static_cast<int>(noise), 0, 100);
    if (now - sent >= 100)
    {
        sent = now;
        P input; input.owner = session.owner; input.epoch = session.epoch;
        input.sequence = ++inputSequence; input.loud = inside && noise >= 100;
        GetPacketFactory().Send(input);
    }
}
void CHomeInvasion::Receive(const P& p)
{
    if (!Enabled() || !p.epoch || !p.sequence) return;
    auto sender = CNetworkPlayerManager::GetPlayer(p.senderPlayerid);
    if (!Eligible(sender)) return;
    if (p.snapshot)
    {
        if (CCoopMission::IsScriptAuthority() || !Owner(sender) || p.owner != sender->m_playerId ||
            sender->m_nRunningMission != 24 || COpCodeSync::IsLocalMissionRunning()) return;
        if (session.owner == p.owner && (p.epoch < session.epoch ||
            (p.epoch == session.epoch && p.sequence <= session.sequence))) return;
        if (p.owner != session.owner || p.epoch != session.epoch) CleanGuest();
        session = p; heard = GetTickCount();
        if (!p.active) CleanGuest();
    }
    else if (CCoopMission::IsScriptAuthority() && active && session.active && p.owner == session.owner && p.epoch == session.epoch)
    {
        auto& input = inputs[sender->m_playerId];
        if (p.sequence <= input.sequence) return;
        input = {p.sequence, GetTickCount(), p.loud};
    }
}
