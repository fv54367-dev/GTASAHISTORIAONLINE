#include "stdafx.h"
#include "CMissionSyncRules.h"
#include "CMissionMirror.h"
#include "CMirrorBlips.h"
#include "COpCodeSync.h"
#include "CCoopMission.h"
#include "CConfigLoader.h"
#include "Commands/Commands/CCommandTeleportPlayersToHostSafely.h"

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

bool CMissionSyncRules::IsEnabled()
{
    return CConfigLoader::ms_bMissionSyncRules;
}

bool CMissionSyncRules::MutesTeleportCommand()
{
    return IsEnabled() && !CMirrorBlips::IsPerPlayerMissionRunning();
}

bool CMissionSyncRules::MutesCheckpointCommands()
{
    return IsEnabled() && CConfigLoader::ms_bNativeMarkers && CMirrorBlips::MutesCoopBlipCommands();
}

void CMissionSyncRules::OnCommandExecuted(CRunningScript* pScript, uint16_t opcode)
{
    opcode &= 0x7FFF;
    if (opcode != 0x00A1 && opcode != 0x0362 && opcode != 0x036A && opcode != 0x0430)
        return;

    if (!MutesTeleportCommand() || COpCodeSync::bProcessingNetworkOpcode || !CNetwork::m_bConnected ||
        !CCoopMission::IsScriptAuthority() || !COpCodeSync::IsScriptSynced(pScript))
        return;

    // the char the command moved is still the first collected parameter
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer || ScriptParams[0] != CPools::GetPedRef(localPlayer))
        return;

    bTeleportPending = true;
}

void CMissionSyncRules::Process()
{
    if (!IsEnabled())
        return;

    if (!bRegistered)
        RegisterSyncedScripts();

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
