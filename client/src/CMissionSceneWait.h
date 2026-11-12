#pragma once

class CRunningScript;

// Every cutscene and scripted scene of a coop mission waits for the players of the mission (all missions, 2026-11-12):
// the authority's script is held right before START_CUTSCENE (02E7) or SWITCH_WIDESCREEN on (02A3) until every player
// of the mission is in the same place as he is (same interior or outside, within range). Who is missing is told in the
// help box of everybody (CMissionHints::AuthorityWait). Interruptor: mission-wait-scenes.
class CMissionSceneWait
{
public:
    // called before every command of every script (CommandHooks): true = do not run it now, the script yields and tries
    // again on the next frame
    static bool ShouldHold(CRunningScript* script, unsigned short opcode);
    // the last hold of this script was released (the scene started, or it gave up)
    static void Reset();
};
