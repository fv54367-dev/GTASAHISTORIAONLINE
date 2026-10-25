#pragma once

#include <cstdint>

class CRunningScript;

// Phase 4 of docs/PLAN_CPP.md: what the mission scripts asked for with Coop.* lines, decided here so the scripts can go
// back to the original ones (analysis: docs/FASE4_ANALISIS.md). Switch `mission-sync-rules`.
//  - Synced scripts: the 100 scripts that call Coop.EnableSyncingThisScript do it on the line after script_name, with no
//    condition, so registering their names up front is the same (the list only grows). Side missions are not here: they
//    are registered when the player picks coop (CCoopMission).
//  - Teleport to the host: 657 of the 661 Coop.TeleportAllNetworkPlayersToHost come right after the mission moves the
//    local player (SET_CHAR_COORDINATES 00A1, WARP_CHAR_FROM_CAR_TO_COORD 0362, WARP_CHAR_INTO_CAR 036A,
//    WARP_CHAR_INTO_CAR_AS_PASSENGER 0430). On the script authority such a move of its own player by a synced mission
//    script teleports the mission's players behind him once the scripts of the frame ran (the heading and interior the
//    script sets right after are taken). The missions that place each player by hand (CMirrorBlips per-player list)
//    keep their own Coop lines.
class CMissionSyncRules
{
public:
    static bool IsEnabled();
    // CMissionMirror::OnCommandExecuted, after every command a script ran
    static void OnCommandExecuted(CRunningScript* pScript, uint16_t opcode);
    // CMissionMirror::OnScriptsProcessed, once per script frame
    static void Process();
    // Coop.TeleportAllNetworkPlayersToHost does nothing: the rule above does it
    static bool MutesTeleportCommand();
    // Coop.Update/RemoveCheckpointForAllNetworkPlayers do nothing: 534 of the 545 updates come with Blip.AddForCoord at
    // the same place (mirrored by CMirrorBlips) and the cylinder is the host's own LOCATE one (CMissionAreaMarkers)
    static bool MutesCheckpointCommands();
};
