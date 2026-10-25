#include "stdafx.h"
#include "CMissionSyncRules.h"
#include "CMissionMirror.h"
#include "CMirrorBlips.h"
#include "COpCodeSync.h"
#include "CCoopMission.h"
#include "CConfigLoader.h"
#include "Commands/Commands/CCommandTeleportPlayersToHostSafely.h"
#include "Commands/Commands/CCommandPutNetworkPlayersInCar.h"
#include "Commands/CommandHooks.h"
#include "UI/CChat.h"
#include "CMissionMode.h"
#include "CMissionLock.h"

static constexpr DWORD MIN_TELEPORT_INTERVAL_MS = 500;
static constexpr int MAX_TELEPORT_SLOTS = 3;

// the scripts in scm/scripts that call Coop.EnableSyncingThisScript (always on the line after script_name)
static const char* const aszSyncedScripts[] = {"BCESAR4", "BCRASH1", "CASIN10", "CASINO1", "CASINO2", "CASINO3",
    "CASINO4", "CASINO5", "CASINO6", "CASINO7", "CASINO9", "CAT1", "CAT2", "CAT3", "CAT4", "CATALIN", "CATCUT", "CESAR1",
    "CRASH1", "CRASH4", "DECON", "DES10", "DES3", "DESERT4", "DESERT6", "DESERT9", "DOC2", "DRIV2", "DRIV3", "DRIV6",
    "DRUGS1", "DRUGS3", "DRUGS4", "FARLIE4", "FINALEA", "FINALEB", "FINALEC", "GARAG1", "GROVE1", "GROVE2", "GUNS1",
    "HEIST1", "HEIST2", "HEIST3", "HEIST4", "HEIST5", "HEIST9", "HOODS5", "INT", "INTRO1", "INTRO2", "LA1FIN2", "MAF4",
    "MANSIO1", "MANSIO2", "MANSIO3", "MANSON5", "MUSIC1", "MUSIC2", "MUSIC3", "MUSIC5", "POOL2", "RIOT1", "RIOT2", "RYDER2",
    "RYDER3", "SCRASH2", "SCRASH3", "SMOKE2", "SMOKE3", "STEAL1", "STEAL2", "STEAL4", "STEAL5", "SWEET1", "SWEET1B",
    "SWEET2", "SWEET3", "SWEET4", "SWEET7", "SYN1", "SYN2", "SYN3", "SYN5", "SYN6", "SYN7", "SYND4", "TORENO1", "TORENO2",
    "TRUTH1", "TRUTH2", "TWAR7", "VCR2", "VCRASH1", "WUZI1", "WUZI2", "WUZI5", "ZERO1", "ZERO2", "ZERO4"};

static bool bRegistered = false;
static bool bTeleportPending = false;
static DWORD nLastTeleport = 0;

static void RegisterSyncedScripts()
{
    for (const char* szName : aszSyncedScripts)
    {
        bool bKnown = false;
        for (size_t i = 0; i < COpCodeSync::ms_iFreeSyncedScript; i++)
        {
            if (_strnicmp(COpCodeSync::ms_aszSyncedScripts[i], szName, 7) == 0)
            {
                bKnown = true;
                break;
            }
        }
        if (bKnown || COpCodeSync::ms_iFreeSyncedScript >= ARRAY_SIZE(COpCodeSync::ms_aszSyncedScripts))
            continue;

        strncpy_s(COpCodeSync::ms_aszSyncedScripts[COpCodeSync::ms_iFreeSyncedScript], 8, szName, 7);
        ++COpCodeSync::ms_iFreeSyncedScript;
    }
    bRegistered = true;
}

// the players of the mission that are not near the area of a LOCATE on the local player (names for the chat)
static bool AreMissionPlayersNear(const CVector& center, float radius, float height, bool b3D, std::string& missing,
    float minReach = 12.0f)
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    const float reach = (std::max)(radius * 3.0f, minReach);
    const float reachZ = (std::max)(height * 3.0f, 10.0f);
    for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (!networkPlayer->m_pPed || !CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
            continue;
        const CVector pos = networkPlayer->m_pPed->GetPosition();
        const float dx = pos.x - center.x, dy = pos.y - center.y;
        const bool bNear = dx * dx + dy * dy <= reach * reach && (!b3D || fabsf(pos.z - center.z) <= reachZ) &&
                           networkPlayer->m_pPed->m_nAreaCode == localPlayer->m_nAreaCode;
        if (!bNear)
        {
            if (!missing.empty())
                missing += ", ";
            missing += networkPlayer->GetName();
        }
    }
    return missing.empty();
}

// the MAIN scripts that start story missions (each one's LOAD_AND_LAUNCH_MISSION ids, checked in the compiled main.scm,
// ours and the original: same global counters). CESAR and BCESAR also start the race tournament (35), a VS battle
// where each player runs his own copy: not here.
static const char* const aszStoryLaunchers[] = {"INT", "SWEET", "CRASH", "RYDER", "SMOKE", "STRAP", "LA1FIN", "BCRASH", "CAT",
    "TRU", "GARAGE", "SCRASH", "WUZI", "SYND", "STEAL", "ZERO", "DESERT", "CASINO", "VCRASH", "DOC", "HEIST", "MANSION",
    "GROVE", "RIOT"};

static bool IsStoryLauncher(CRunningScript* script)
{
    if (script->m_bIsMission)
        return false;
    for (const char* szName : aszStoryLaunchers)
    {
        if (_strnicmp(script->m_szName, szName, 8) == 0)
            return true;
    }
    return false;
}

// CAN_PLAYER_START_MISSION (03EE), which every launcher checks right after its start marker: the coop start rules the
// Coop.LocateAllPlayersOnFoot3D of SWEET and INT apply, for every story launcher. In coop only the script authority
// starts the mission and only with every player of the mission next to him; alone (F1 individual, everybody else
// individual, Cesar Vialpando) he starts it as in the original game. The story mission lock is checked as well.
static bool FilterMissionStart(CRunningScript* script)
{
    // ours: SWEET and INT already did all of this in Coop.LocateAllPlayersOnFoot3D
    const bool bSweet = _strnicmp(script->m_szName, "SWEET", 8) == 0;
    if (!CConfigLoader::ms_bVanillaScripts && (bSweet || _strnicmp(script->m_szName, "INT", 8) == 0))
        return true;

    // the Sweet counter ($flag_sweet_mission_counter, ScriptSpace+1808 in both main.scm): 6 launches Cesar Vialpando
    const int sweetCounter = bSweet ? *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]) : -1;
    if (bSweet && sweetCounter >= 0 && sweetCounter <= 255)
        CMissionMode::UpdateSweetProgress(sweetCounter);
    const bool bIndividualOnly = bSweet && sweetCounter == 6;
    const int missionId = (bSweet && sweetCounter >= 0 && sweetCounter <= 6) ? 13 + sweetCounter : -1;

    if (CMissionLock::IsLaunchBlocked(script, missionId))
        return false;

    const bool bAlone = CMissionMode::IsPlayingAlone() || bIndividualOnly || CCoopMission::IsLocalIndividualMission();
    if (bAlone)
        return true;

    std::string name;
    int theirCounter = 0;
    if (bSweet && CMissionMode::FindSweetMismatch(sweetCounter, name, theirCounter))
    {
        CMissionMode::ShowProgressMismatch(name, theirCounter, sweetCounter);
        return false;
    }

    // a coop guest never starts it: the authority runs it for everybody
    if (!CCoopMission::IsScriptAuthority())
        return false;

    std::string missing;
    // the start marker is small: everybody within a few metres of him
    if (!AreMissionPlayersNear(FindPlayerCoors(0), 1.0f, 1.0f, true, missing, 4.0f))
    {
        static DWORD nLastMessage = 0;
        if (GetTickCount() - nLastMessage > 5000)
        {
            nLastMessage = GetTickCount();
            CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Esperando a %s en el marcador para empezar la mision.", missing.c_str());
            CMissionMirror::LogEventf("rule-start-wait launcher=%.8s missing=%s", script->m_szName, missing.c_str());
        }
        return false;
    }
    return true;
}

static bool __cdecl FilterCompareFlag(CRunningScript* script, bool state)
{
    if (!state || script->m_bNotFlag || !CMissionSyncRules::IsEnabled() || CommandHooks::GetCurrentScript() != script)
        return state;

    const uint16_t opcode = CommandHooks::GetCurrentCommand() & 0x7FFF;
    if (opcode == 0x03EE)
        return (CNetwork::m_bConnected && IsStoryLauncher(script)) ? FilterMissionStart(script) : state;

    const bool b2D = opcode >= 0x00EC && opcode <= 0x00F1;
    const bool b3D = opcode >= 0x00FE && opcode <= 0x0103;
    if (!b2D && !b3D)
        return state;

    // 2D: char, x, y, radius x, radius y, sphere; 3D: char, x, y, z, radius x, y, z, sphere
    const int sphereParam = b3D ? 7 : 5;
    if (ScriptParams[sphereParam] == 0 || !script->m_bIsMission || !CNetwork::m_bConnected ||
        !CCoopMission::IsScriptAuthority() || !COpCodeSync::IsScriptSynced(script) ||
        !CMissionSyncRules::IsStoryScript(script) || CMirrorBlips::IsPerPlayerMissionRunning())
        return state;

    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer || ScriptParams[0] != CPools::GetPedRef(localPlayer))
        return state;

    const float* params = reinterpret_cast<const float*>(&ScriptParams[1]);
    const CVector center(params[0], params[1], b3D ? params[2] : 0.0f);
    const float radius = (std::max)(params[b3D ? 3 : 2], params[b3D ? 4 : 3]);
    const float height = b3D ? params[5] : 0.0f;

    std::string missing;
    if (AreMissionPlayersNear(center, radius, height, b3D, missing))
        return state;

    static DWORD nLastMessage = 0;
    if (GetTickCount() - nLastMessage > 5000)
    {
        nLastMessage = GetTickCount();
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Esperando a %s para seguir la mision.", missing.c_str());
        CMissionMirror::LogEventf("rule-wait opcode=%04X at=%.1f,%.1f missing=%s", opcode, center.x, center.y, missing.c_str());
    }
    return false;
}

static void __declspec(naked) CRunningScript__UpdateCompareFlag_Hook()
{
    __asm
    {
        push ecx
        push dword ptr [esp + 8]
        push ecx
        call FilterCompareFlag
        add esp, 8
        pop ecx
        mov byte ptr [esp + 4], al

        // the instruction the jump replaced, then the rest of the function
        mov al, byte ptr [ecx + 0xD2]
        push 0x4859D6
        ret
    }
}

void CMissionSyncRules::InjectHooks()
{
    // mov al, [ecx + 0xD2]: only patched while the 1.0 US bytes are there
    const uint8_t expected[] = {0x8A, 0x81, 0xD2, 0x00, 0x00, 0x00};
    if (memcmp(reinterpret_cast<const void*>(0x4859D0), expected, sizeof(expected)) == 0)
    {
        patch::RedirectJump(0x4859D0, CRunningScript__UpdateCompareFlag_Hook);
        patch::Nop(0x4859D5, 1);
    }
}

bool CMissionSyncRules::IsEnabled()
{
    return CConfigLoader::ms_bMissionSyncRules;
}

bool CMissionSyncRules::IsStoryScript(CRunningScript* pScript)
{
    if (pScript == nullptr)
        return false;
    for (const char* szName : aszSyncedScripts)
    {
        if (_strnicmp(pScript->m_szName, szName, 7) == 0)
            return true;
    }
    return false;
}

bool CMissionSyncRules::MutesTeleportCommand(CRunningScript* pScript)
{
    return IsEnabled() && IsStoryScript(pScript) && !CMirrorBlips::IsPerPlayerMissionRunning();
}

bool CMissionSyncRules::MutesCheckpointCommands(CRunningScript* pScript)
{
    return IsEnabled() && IsStoryScript(pScript) && CConfigLoader::ms_bNativeMarkers && CMirrorBlips::MutesCoopBlipCommands();
}

static void OnCarBlipAdded(CRunningScript* pScript);

void CMissionSyncRules::OnCommandExecuted(CRunningScript* pScript, uint16_t opcode)
{
    opcode &= 0x7FFF;
    if (opcode == 0x0186 && IsEnabled())
    {
        OnCarBlipAdded(pScript);
        return;
    }
    if (opcode != 0x00A1 && opcode != 0x0362 && opcode != 0x036A && opcode != 0x0430)
        return;

    if (!MutesTeleportCommand(pScript) || COpCodeSync::bProcessingNetworkOpcode || !CNetwork::m_bConnected ||
        !CCoopMission::IsScriptAuthority() || !COpCodeSync::IsScriptSynced(pScript))
        return;

    // the char the command moved is still the first collected parameter
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer || ScriptParams[0] != CPools::GetPedRef(localPlayer))
        return;

    bTeleportPending = true;
}

// a synced story mission runs here (this game is its authority)
static bool IsStoryMissionRunning()
{
    for (CRunningScript* script = CTheScripts::pActiveScripts; script; script = script->m_pNext)
    {
        if (script->m_bIsMission && CMissionSyncRules::IsStoryScript(script) && COpCodeSync::IsScriptSynced(script))
            return true;
    }
    return false;
}

// Original scripts only (ours give each player his own vehicle by hand in the missions that need it). A two-wheeler the
// mission marks for the player (ADD_BLIP_FOR_CAR on a mission bike: Big Smoke's BMX) has no seat for the others, so each
// player of the mission gets an equal one parked next to it, with his own blip, and gets on it by himself; the blip of
// the authority's bike is not mirrored (each one has his own). Nobody is put in a vehicle: when the authority gets into
// a mission car nothing happens, the others take its free seats or a car of their own.
static constexpr int MAX_OBJECTIVE_VEHICLES = 8;
static int aObjectiveVehicles[MAX_OBJECTIVE_VEHICLES];
static int nObjectiveVehicles = 0;

static bool IsTwoWheeler(CVehicle* pVehicle)
{
    return pVehicle->m_nVehicleSubType == static_cast<unsigned int>(VEHICLE_BIKE) ||
           pVehicle->m_nVehicleSubType == static_cast<unsigned int>(VEHICLE_BMX);
}

// ADD_BLIP_FOR_CAR (0186) has run: ScriptParams[0] holds the new blip
static void OnCarBlipAdded(CRunningScript* pScript)
{
    if (!CConfigLoader::ms_bVanillaScripts || COpCodeSync::bProcessingNetworkOpcode || !CNetwork::m_bConnected ||
        !CCoopMission::IsScriptAuthority() || !CMissionSyncRules::IsStoryScript(pScript) ||
        !COpCodeSync::IsScriptSynced(pScript))
        return;

    const int blip = ScriptParams[0];
    const int index = CRadar::GetActualBlipArrayIndex(blip);
    if (index < 0)
        return;
    const int vehicleRef = static_cast<int>(CRadar::ms_RadarTrace[index].m_nEntityHandle);
    CVehicle* pVehicle = CPools::GetVehicle(vehicleRef);
    if (!pVehicle || pVehicle->m_nCreatedBy != MISSION_VEHICLE || !IsTwoWheeler(pVehicle))
        return;

    CMirrorBlips::Disown(static_cast<uint32_t>(blip));

    for (int i = 0; i < nObjectiveVehicles; i++)
    {
        if (aObjectiveVehicles[i] == vehicleRef)
            return;  // the blip again (the authority got off it): the copies are already there
    }
    if (nObjectiveVehicles < MAX_OBJECTIVE_VEHICLES)
        aObjectiveVehicles[nObjectiveVehicles++] = vehicleRef;

    const int copies = CCommandPutNetworkPlayersInCar::ParkCopiesNextTo(pVehicle);
    CMissionMirror::LogEventf("rule-objective-vehicle model=%d copies=%d", pVehicle->m_nModelIndex, copies);
}

void CMissionSyncRules::Process()
{
    if (!IsEnabled())
        return;

    if (!bRegistered)
        RegisterSyncedScripts();

    CCommandPutNetworkPlayersInCar::ProcessParkedCopies();
    if (nObjectiveVehicles > 0 && !IsStoryMissionRunning())
        nObjectiveVehicles = 0;

    if (!bTeleportPending)
        return;

    const DWORD now = GetTickCount();
    if (now - nLastTeleport < MIN_TELEPORT_INTERVAL_MS)
        return;  // stays pending: once more after the interval, from where the host ended up
    bTeleportPending = false;
    nLastTeleport = now;

    if (!CCoopMission::IsScriptAuthority() || !FindPlayerPed(0))
        return;

    CNetworkPlayer* networkPlayers[MAX_TELEPORT_SLOTS];
    int playerCount = 0;
    for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (playerCount < MAX_TELEPORT_SLOTS && networkPlayer->m_pPed && CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
            networkPlayers[playerCount++] = networkPlayer;
    }
    CCommandTeleportPlayersToHostSafely::TeleportToHost(networkPlayers, playerCount);
    CMissionMirror::LogEventf("rule-teleport players=%d", playerCount);
}
