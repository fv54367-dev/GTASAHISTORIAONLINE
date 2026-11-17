#include "CHighStakesRace.h"
#include "stdafx.h"
#include "CHomeInvasion.h"
#include <CFireManager.h>
#include "CJustBusinessEscort.h"
#include "CActivityChallenge.h"
#include "CPatientHandover.h"
#include "CCoopPool.h"
#include "CCoopLowrider.h"
#include "CMissionSyncRules.h"
#include "CMissionGuestCounts.h"
#include "CMissionGuestActions.h"
#include "CMissionMirror.h"
#include "CMirrorBlips.h"
#include "COpCodeSync.h"
#include "CCoopMission.h"
#include "CConfigLoader.h"
#include "Commands/Commands/CCommandTeleportPlayersToHostSafely.h"
#include "Commands/Commands/CCommandPutNetworkPlayersInCar.h"
#include "Commands/Commands/CCommandIsAnyNetworkPlayerInArea3D.h"
#include "Commands/CommandHooks.h"
#include "UI/CChat.h"
#include "CMissionMode.h"
#include "CMissionLock.h"
#include "CMissionHints.h"
#include "CMissionSceneWait.h"
#include "CNetworkStaticBlip.h"
#include "network/packets/mission_wait_notice.h"
#include "network/packets/scripts.h"
#include "CPedGroups.h"
#include "CPedIntelligence.h"
#include "CEntryExit.h"
#include "CEntryExitManager.h"
#include "CEntryExitMarkerSync.h"
#include "CCutsceneMgr.h"

static constexpr DWORD MIN_TELEPORT_INTERVAL_MS = 500;
static constexpr int MAX_TELEPORT_SLOTS = 3;
// Remote cameras are unknown: nearby mission players might see the entity.
static constexpr float ON_SCREEN_SHARED_RADIUS = 120.0f;
// INTRO1 moves the Ballas car (51@) 40 m behind the host when it is 50 m away and off his screen (INTRO1.txt:1344): a
// guest this near may be looking at it, so the jump is not done
static constexpr float ON_SCREEN_SHARED_CAR_RADIUS = 250.0f;

// the scripts in scm/scripts that call Coop.EnableSyncingThisScript (always on the line after script_name)
static const char* const aszSyncedScripts[] = {"BCESAR4", "BCRASH1", "CASIN10", "CASINO1", "CASINO2", "CASINO3",
    "CASINO4", "CASINO5", "CASINO6", "CASINO7", "CASINO9", "CAT1", "CAT2", "CAT3", "CAT4", "CATALIN", "CATCUT", "CESAR1",
    "CRASH1", "CRASH4", "DECON", "DES10", "DES3", "DESERT4", "DESERT6", "DESERT9", "DOC2", "DRIV2", "DRIV3", "DRIV6",
    "DRUGS1", "DRUGS3", "DRUGS4", "FARLIE4", "FINALEA", "FINALEB", "FINALEC", "GARAG1", "GROVE1", "GROVE2", "GUNS1",
    "HEIST1", "HEIST2", "HEIST3", "HEIST4", "HEIST5", "HEIST9", "HOODS5", "INT", "INTRO1", "INTRO2", "LA1FIN2", "MAF4",
    "MANSIO1", "MANSIO2", "MANSIO3", "MANSON5", "MUSIC1", "MUSIC2", "MUSIC3", "MUSIC5", "POOL2", "RIOT1", "RIOT2", "RYDER2",
    "RYDER3", "SCRASH2", "SCRASH3", "SMOKE2", "SMOKE3", "STEAL1", "STEAL2", "STEAL4", "STEAL5", "SWEET1", "SWEET1B",
    "SWEET2", "SWEET3", "SWEET4", "SWEET6", "SWEET7", "SYN1", "SYN2", "SYN3", "SYN5", "SYN6", "SYN7", "SYND4", "TORENO1", "TORENO2",
    "TRUTH1", "TRUTH2", "TWAR7", "VCR2", "VCRASH1", "WUZI1", "WUZI2", "WUZI5", "ZERO1", "ZERO2", "ZERO4"};

static bool bRegistered = false;
static bool bTeleportPending = false;
static DWORD nLastTeleport = 0;
// T97: a pending gather leaves out the players already this near the host (0 = everybody, as before)
static float fGatherSkipNear = 0.0f;
// T97 MUSIC1: when the arrival scene at the beach party started (its ground snap of the host follows in the same tick)
static DWORD nBeachArrivalTick = 0;
static bool bBeachArrived = false;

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

static bool IsPedNearMissionLocate(CPed* ped, const CVector& center, float radius, float height, bool b3D,
    unsigned int areaCode, float minReach = 12.0f)
{
    const float reach = (std::max)(radius * 3.0f, minReach);
    const float reachZ = (std::max)(height * 3.0f, 10.0f);
    const CVector pos = ped->GetPosition();
    const float dx = pos.x - center.x, dy = pos.y - center.y;
    return dx * dx + dy * dy <= reach * reach && (!b3D || fabsf(pos.z - center.z) <= reachZ) &&
        ped->m_nAreaCode == areaCode;
}

// the players of the mission that are not near the area of a LOCATE on the local player (names for the chat)
static bool AreMissionPlayersNear(const CVector& center, float radius, float height, bool b3D, std::string& missing,
    float minReach = 12.0f)
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (!networkPlayer->m_pPed || !CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
            continue;
        const bool bNear = !CMissionLock::IsIndependentIntro(networkPlayer->m_nRunningMission) &&
            IsPedNearMissionLocate(networkPlayer->m_pPed, center, radius, height, b3D, localPlayer->m_nAreaCode, minReach);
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

    // original INT asks CAN_PLAYER_START_MISSION at CJ's door and at Ryder's before it checks which of the two is due:
    // walking past CJ's door with Ryder pending said "waiting for..." (testeo 14-11). Not the due spot: no wait, and the
    // script itself launches nothing there
    if (CConfigLoader::ms_bVanillaScripts && _strnicmp(script->m_szName, "INT", 8) == 0)
    {
        const int counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1792]);
        const float* spot = reinterpret_cast<const float*>(&CTheScripts::ScriptSpace[counter == 0 ? 1836 : 1860]);
        const CVector at = FindPlayerCoors(0);
        if (counter < 0 || counter > 1 || fabsf(at.x - spot[0]) > 4.0f || fabsf(at.y - spot[1]) > 4.0f)
            return true;
    }

    // the Sweet counter ($flag_sweet_mission_counter, ScriptSpace+1808 in both main.scm): 6 launches Cesar Vialpando
    const int sweetCounter = bSweet ? *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]) : -1;
    if (bSweet && sweetCounter >= 0 && sweetCounter <= 255)
        CMissionMode::UpdateSweetProgress(sweetCounter);
    const bool bIndividualOnly = bSweet && sweetCounter == 6 &&
        !(CConfigLoader::ms_bCoopLowrider && CConfigLoader::ms_bVanillaScripts);
    const int missionId = (bSweet && sweetCounter >= 0 && sweetCounter <= 6) ? 13 + sweetCounter : -1;

    if (CMissionLock::IsLaunchBlocked(script, missionId))
        return false;

    const bool bAlone = CMissionMode::IsPlayingAlone() || bIndividualOnly || CCoopMission::IsLocalIndividualMission();
    if (bAlone)
        return true;

    // the launcher never reaches its own "come back at..." text from here on: show it to this player
    CMissionHints::OnLauncherAsked(script);

    // every story chain: the players of the mission have to be at the same mission of it, each one by his own progress
    // (a guest that passed Home Invasion alone started it again with a host that had not, 12.11)
    {
        std::string other;
        int theirs = 0, mine = 0;
        const int chain = CMissionMode::LauncherChain(script->m_szName);
        if (CConfigLoader::ms_bVanillaScripts && CMissionMode::FindChainMismatch(chain, other, theirs, mine))
        {
            CMissionMode::ShowChainMismatch(chain, other, theirs, mine);
            return false;
        }
    }

    std::string name;
    int theirCounter = 0;
    if (bSweet && !CConfigLoader::ms_bVanillaScripts && CMissionMode::FindSweetMismatch(sweetCounter, name, theirCounter))
    {
        CMissionMode::ShowProgressMismatch(name, theirCounter, sweetCounter);
        return false;
    }

    std::string missing;
    // a coop guest never starts it: the authority runs it for everybody. The authority only tells who is missing when
    // he is in the marker himself: a guest here alone sees who he waits for.
    if (!CCoopMission::IsScriptAuthority())
    {
        bool bAllHere = AreMissionPlayersNear(FindPlayerCoors(0), 1.0f, 1.0f, true, missing, 4.0f);
        // The host's own launcher only asks with him inside its small marker (1.2 m): 4 m from us is not enough. Next to
        // the guest but off the marker, neither game said anything and the mission never started (Cesar Vialpando, 14-11).
        if (bAllHere && !CCoopMission::IsRunning())
        {
            const CVector at = FindPlayerCoors(0);
            for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
            {
                if (!networkPlayer->m_bIsHost || !networkPlayer->m_pPed || !CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
                    continue;
                const CVector pos = networkPlayer->m_pPed->GetPosition();
                if ((pos.x - at.x) * (pos.x - at.x) + (pos.y - at.y) * (pos.y - at.y) > 2.0f * 2.0f)
                {
                    missing = networkPlayer->GetName();
                    bAllHere = false;
                }
            }
        }
        if (!bAllHere)
            CMissionHints::LocalStartWait(missing);
        static DWORD nLastGuestLog = 0;
        if (GetTickCount() - nLastGuestLog > 5000)
        {
            nLastGuestLog = GetTickCount();
            CMissionMirror::LogEventf("rule-start-ask launcher=%.8s authority=0 missing=%s", script->m_szName, missing.c_str());
        }
        return false;
    }

    // the start marker is small: everybody within a few metres of him
    if (!AreMissionPlayersNear(FindPlayerCoors(0), 1.0f, 1.0f, true, missing, 4.0f))
    {
        CMissionHints::AuthorityWait(Packets::Scripts::MissionWaitNotice::START, missing);
        static DWORD nLastMessage = 0;
        if (GetTickCount() - nLastMessage > 5000)
        {
            nLastMessage = GetTickCount();
            if (!CMissionHints::WaitNoticesEnabled())
            {
                CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Esperando a %s en el marcador para empezar la mision.", missing.c_str());
                CMissionHints::Help("Esperando a " + missing + " en el marcador para empezar la mision.");
            }
            CMissionMirror::LogEventf("rule-start-wait launcher=%.8s missing=%s", script->m_szName, missing.c_str());
        }
        return false;
    }
    return true;
}

#include "CMissionSyncRules_Locates.inc"
#include "CMissionSyncRules_GuestCarFilters.inc"
#include "CMissionSyncRules_MissionFilters.inc"
namespace { bool __cdecl GenericSave_OwnProgress(int arg); }  // the guest launchers, below

void CMissionSyncRules::InjectHooks()
{
    // mov al, [ecx + 0xD2]: only patched while the 1.0 US bytes are there
    const uint8_t expected[] = {0x8A, 0x81, 0xD2, 0x00, 0x00, 0x00};
    if (memcmp(reinterpret_cast<const void*>(0x4859D0), expected, sizeof(expected)) == 0)
    {
        patch::RedirectJump(0x4859D0, CRunningScript__UpdateCompareFlag_Hook);
        patch::Nop(0x4859D5, 1);
    }
    // the save of C_PcSave::SaveSlot: call GenericSave (E8 to 0x5D13E0), only with those bytes there
    const uint8_t saveCall[] = {0xE8, 0x5A, 0x83, 0xFB, 0xFF};
    if (memcmp(reinterpret_cast<const void*>(0x619081), saveCall, sizeof(saveCall)) == 0)
        patch::RedirectCall(0x619081, GenericSave_OwnProgress);
}

bool CMissionSyncRules::IsEnabled()
{
    return CConfigLoader::ms_bMissionSyncRules;
}

bool CMissionSyncRules::IsStoryScript(CRunningScript* pScript)
{
    if (pScript == nullptr)
        return false;
    if (CCoopPool::Enabled() && CCoopPool::IsPool(pScript)) return false;
    if (_strnicmp(pScript->m_szName, "SWEET6", 8) == 0 &&
        (!CConfigLoader::ms_bCoopLowrider || !CConfigLoader::ms_bVanillaScripts))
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

#include "CMissionSyncRules_OpcodeHandlers.inc"
#include "CMissionSyncRules_GuestVehicles.inc"
#include "CMissionSyncRules_Counters.inc"
// T98 (mission-host-driver-hint): a guest at the wheel of a vehicle the mission made, where the mission needs the host
// himself in it (requiresHostCar or one of its excluded sections), is told so in his help box
static void ProcessHostDriverHint()
{
    if (!CConfigLoader::ms_bMissionHostDriverHint || !CMissionSyncRules::IsEnabled() || !CNetwork::m_bConnected ||
        COpCodeSync::bProcessingNetworkOpcode || !CCoopMission::IsScriptAuthority() || !FindPlayerPed(0))
        return;
    CRunningScript* mission = nullptr;
    for (auto script = CTheScripts::pActiveScripts; script; script = script->m_pNext)
        if (script->m_bIsMission && CMissionSyncRules::IsStoryScript(script) && COpCodeSync::IsScriptSynced(script))
            mission = script;
    if (!mission || !IsHostCarRequired(mission, mission->m_pCurrentIP))
        return;
    static std::unordered_map<uint32_t, DWORD> lastHint;
    const DWORD now = GetTickCount();
    for (auto guest : CNetworkPlayerManager::m_pPlayers)
    {
        CPed* ped = guest->m_pPed;
        if (!ped || guest->m_bDead || ped->m_fHealth <= 0.0f || !CCoopMission::ShouldIncludeNetworkPlayer(guest) ||
            !ped->m_nPedFlags.bInVehicle || !ped->m_pVehicle || ped->m_pVehicle->m_pDriver != ped ||
            !IsMissionCleanupVehicle(ped->m_pVehicle) || CCommandPutNetworkPlayersInCar::IsParkedCopy(ped->m_pVehicle))
            continue;
        DWORD& last = lastHint[guest->m_playerId.value()];
        if (last && now - last < 6000)
            continue;
        last = now;
        Packets::Scripts::MissionScriptedExit packet{};
        packet.playerid = guest->m_playerId;
        packet.opcode = CMissionSyncRules::HOST_DRIVER_HINT_OPCODE;
        GetPacketFactory().Send(packet);
        CMissionMirror::LogEventf("rule-host-driver-hint script=%.8s ip=%d player=%u model=%d", mission->m_szName,
            (int)(mission->m_pCurrentIP - mission->m_pBaseIP), guest->m_playerId.value(), ped->m_pVehicle->m_nModelIndex);
    }
}

// T98 (music1-garage-host-driver): MUSIC1_11889 drives the van into the garage with a sequence on $scplayer
// (TASK_CAR_DRIVE_TO_COORD, MUSIC1_12313) and only warps him in when he is on foot (MUSIC1_12103). With the host as a
// passenger and a guest at the wheel the task never finishes and the scene hangs until it is skipped. At OPEN_GARAGE
// (0360, MUSIC1_11920, during the fade) the guest is taken out and the host is put at the wheel.
static void OnMusic1GarageOpen(CRunningScript* script)
{
    if (!CConfigLoader::ms_bMusic1GarageHostDriver || !CConfigLoader::ms_bVanillaScripts || !script ||
        !script->m_bIsMission || _strnicmp(script->m_szName, "MUSIC1", 8) != 0 || COpCodeSync::bProcessingNetworkOpcode ||
        !CNetwork::m_bConnected || !CCoopMission::IsScriptAuthority() || !COpCodeSync::IsScriptSynced(script))
        return;
    CPlayerPed* host = FindPlayerPed(0);
    if (!host || host->m_fHealth <= 0.0f || !host->m_nPedFlags.bInVehicle || !host->m_pVehicle)
        return;
    CVehicle* van = host->m_pVehicle;
    CNetworkPlayer* driver = van->m_pDriver ? CNetworkPlayerManager::GetPlayer(van->m_pDriver) : nullptr;
    if (van->m_pDriver == host || !driver || van->m_nModelIndex != 413 || !IsMissionCleanupVehicle(van))
        return;
    Packets::Scripts::MissionScriptedExit packet{};
    packet.playerid = driver->m_playerId;
    packet.opcode = 0x0362;  // WARP_CHAR_FROM_CAR_TO_COORD on the guest (his handler flushes him out)
    GetPacketFactory().Send(packet);
    // the copy leaves the seat here now; its late driver updates do not take it back (IsSeatHeldLocally)
    driver->RemoveFromVehicle(van);
    const int hostRef = CPools::GetPedRef(host);
    const CVector pos = host->GetPosition();
    Command<Commands::WARP_CHAR_FROM_CAR_TO_COORD>(hostRef, pos.x, pos.y, pos.z + 1.0f);
    Command<Commands::WARP_CHAR_INTO_CAR>(hostRef, CPools::GetVehicleRef(van));
    CMissionMirror::LogEventf("rule-music1-garage-host-driver player=%u driver-now=%d", driver->m_playerId.value(),
        van->m_pDriver == host ? 1 : 0);
}

void CMissionSyncRules::Process()
{
    ProcessGuestStoryLaunchers();
    ProcessHostDriverHint();
    if (!COpCodeSync::bProcessingNetworkOpcode)
        TrackHoodInterior();
    ProcessAllyFollowArea();
    ProcessEntryWindow();
    ProcessGuestCar();
    CCommandTeleportPlayersToHostSafely::ProcessPendingTeleport();
    CCommandPutNetworkPlayersInCar::ProcessPendingBoarding();
    ProcessDriveByGuestCars();
    ProcessLosSepulcrosGuestCars();
    ProcessManagementPier();
    ProcessRobbingUncleSamGuestCars();
    ProcessHomeInvasionGuestCars();
    ProcessDriveThruGuestCars();
    ProcessCatalystGuestCars();
    ProcessRunningDogGuestCars();
    ProcessWrongSideTracksGuestCars();
    ProcessBeachArrival();
    ProcessJustBusinessGuestCars();
    ProcessCountrysideGuestVehicles();
    CJustBusinessEscort::Process();
    ProcessTripSkip();
    ProcessMissionBoarding();
    ProcessOgLocGuestCar();
    CCommandPutNetworkPlayersInCar::ProcessGuestVehicles();
    if (!IsEnabled())
        return;

    if (!bRegistered)
        RegisterSyncedScripts();

    if (!IsStoryMissionRunning())
    {
        bDriveThruGuestCarTriggered = false;
        bOgLocGuestCarTriggered = false;
        bOgLocBikesTriggered = false;
        ogLocCarRef = -1;
        CCommandPutNetworkPlayersInCar::ResetMissionGuestCar();
    }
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
    int playerCount = 0, nearCount = 0;
    const float skipNear = fGatherSkipNear;
    fGatherSkipNear = 0.0f;
    CPlayerPed* host = FindPlayerPed(0);
    for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (playerCount < MAX_TELEPORT_SLOTS && networkPlayer->m_pPed && CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
        {
            CPed* ped = networkPlayer->m_pPed;
            const CVector delta = ped->GetPosition() - host->GetPosition();
            if (skipNear > 0.0f && ped->m_nAreaCode == host->m_nAreaCode &&
                delta.x * delta.x + delta.y * delta.y <= skipNear * skipNear)
            {
                ++nearCount;
                continue;
            }
            networkPlayers[playerCount++] = networkPlayer;
        }
    }
    CCommandTeleportPlayersToHostSafely::TeleportToHost(networkPlayers, playerCount);
    CMissionMirror::LogEventf("rule-teleport players=%d near-kept=%d", playerCount, nearCount);
}
