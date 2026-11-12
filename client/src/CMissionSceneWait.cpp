#include "stdafx.h"
#include "CMissionSceneWait.h"
#include "CConfigLoader.h"
#include "CCoopMission.h"
#include "CMirrorBlips.h"
#include "CMissionHints.h"
#include "CMissionLock.h"
#include "CMissionMirror.h"
#include "CMissionSyncRules.h"
#include "COpCodeSync.h"
#include "CNetwork.h"
#include "CNetworkPlayer.h"
#include "CNetworkPlayerManager.h"
#include "UI/CChat.h"
#include "network/packets/mission_wait_notice.h"
#include "CCutsceneMgr.h"
#include <string>

// gta-reversed eScriptCommands.h: COMMAND_START_CUTSCENE = 0x02E7, COMMAND_SWITCH_WIDESCREEN = 0x02A3 (its parameter is
// a bool). Both are run by the authority's script only; the guests get them over the opcode sync afterwards.
namespace
{
constexpr uint16_t OP_START_CUTSCENE = 0x02E7;
constexpr uint16_t OP_SWITCH_WIDESCREEN = 0x02A3;
// outside, and inside an interior (the houses of the missions are big): how far a player may be and still count as there
constexpr float RANGE_OUTSIDE = 35.0f;
constexpr float RANGE_INSIDE = 80.0f;
// a scene never waits longer than this (a player stuck behind a wall must not hold the mission for ever)
constexpr DWORD GIVE_UP_MS = 90000;

const uint8_t* s_holdIp = nullptr;
DWORD s_holdStart = 0;
DWORD s_lastLog = 0;

// SWITCH_WIDESCREEN(true) with a literal parameter (a variable is not a scene start we can read here)
bool IsWidescreenOn(const CRunningScript* script)
{
    const uint8_t* ip = script->m_pCurrentIP;
    if (!ip)
        return false;
    switch (ip[2])
    {
        case 0x04: return ip[3] != 0;  // int8
        case 0x05: return *reinterpret_cast<const int16_t*>(ip + 3) != 0;
        case 0x01: return *reinterpret_cast<const int32_t*>(ip + 3) != 0;
    }
    return false;
}

// the mission players that are not where the authority is; missing = names, ", " between them
bool FindMissing(CPlayerPed* host, std::string& missing, bool& inOtherPlace, bool& hostInside)
{
    const unsigned area = host->m_nAreaCode;
    hostInside = area != 0;
    const CVector origin = FindPlayerCoors(0);
    const float range = area != 0 ? RANGE_INSIDE : RANGE_OUTSIDE;
    inOtherPlace = false;
    for (auto player : CNetworkPlayerManager::m_pPlayers)
    {
        CPed* ped = player->m_pPed;
        if (!ped || player->m_bDead || ped->m_fHealth <= 0.0f || !CCoopMission::ShouldIncludeNetworkPlayer(player) ||
            CMissionLock::IsIndependentIntro(player->m_nRunningMission))
            continue;
        bool here = ped->m_nAreaCode == area;
        if (here)
        {
            if (ped->m_nPedFlags.bInVehicle && !ped->m_pVehicle)
                continue;  // between two vehicles of the sync: not known, do not hold for it
            const CVector pos = ped->m_nPedFlags.bInVehicle ? ped->m_pVehicle->GetPosition() : ped->GetPosition();
            const float dx = pos.x - origin.x, dy = pos.y - origin.y;
            here = dx * dx + dy * dy <= range * range;
        }
        else
            inOtherPlace = true;
        if (here)
            continue;
        if (!missing.empty())
            missing += ", ";
        missing += player->GetName();
    }
    return missing.empty();
}
}

void CMissionSceneWait::Reset()
{
    s_holdIp = nullptr;
    s_holdStart = 0;
}

bool CMissionSceneWait::ShouldHold(CRunningScript* script, unsigned short opcode)
{
    if (opcode != OP_START_CUTSCENE && opcode != OP_SWITCH_WIDESCREEN)
        return false;
    if (!CConfigLoader::ms_bMissionWaitScenes || !script || !script->m_bIsMission || !CNetwork::m_bConnected ||
        COpCodeSync::bProcessingNetworkOpcode || !CCoopMission::IsScriptAuthority())
        return false;
    if (opcode == OP_SWITCH_WIDESCREEN && (!IsWidescreenOn(script) || TheCamera.m_bWideScreenOn))
        return false;
    if (CCutsceneMgr::ms_running || !COpCodeSync::IsScriptSynced(script) || !CMissionSyncRules::IsStoryScript(script) ||
        CMirrorBlips::IsPerPlayerMissionRunning())
        return false;
    CPlayerPed* host = FindPlayerPed(0);
    if (!host || host->m_fHealth <= 0.0f || CWorld::Players[0].m_nPlayerState == PLAYERSTATE_HASDIED ||
        CWorld::Players[0].m_nPlayerState == PLAYERSTATE_HASBEENARRESTED)
        return false;

    std::string missing;
    bool inOtherPlace = false, hostInside = false;
    const DWORD now = GetTickCount();
    if (FindMissing(host, missing, inOtherPlace, hostInside))
    {
        if (s_holdIp)
            CMissionMirror::LogEventf("rule-wait-scene-go opcode=%04X waited=%u ms", opcode, now - s_holdStart);
        Reset();
        return false;
    }
    if (s_holdIp != script->m_pCurrentIP)
    {
        s_holdIp = script->m_pCurrentIP;
        s_holdStart = now;
    }
    if (now - s_holdStart >= GIVE_UP_MS)
    {
        CMissionMirror::LogEventf("rule-wait-scene-giveup opcode=%04X missing=%s", opcode, missing.c_str());
        Reset();
        return false;
    }

    using Notice = Packets::Scripts::MissionWaitNotice;
    CMissionHints::AuthorityWait(!inOtherPlace ? Notice::MARKER : (hostInside ? Notice::ENTER_INTERIOR : Notice::LEAVE_INTERIOR),
        missing);
    if (now - s_lastLog > 5000)
    {
        s_lastLog = now;
        if (!CMissionHints::WaitNoticesEnabled())
            CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Esperando a %s para empezar la escena.", missing.c_str());
        CMissionMirror::LogEventf("rule-wait-scene opcode=%04X area=%d missing=%s", opcode, (int)host->m_nAreaCode,
            missing.c_str());
    }
    return true;
}
