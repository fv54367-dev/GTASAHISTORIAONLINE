#pragma once
#include <string>

class CRunningScript;

// Hints in the game's own style (native font): the help box (top left) and the mission text (bottom)
class CMissionHints
{
public:
    static bool Enabled();

    // text that is not in the GXT in the help box (CHud::SetHelpMessage copies it); '~' and non-ASCII are replaced
    static void Help(const std::string& text);

    // the game's fonts have no accents: a -> a, n -> n (UTF-8 or Latin-1), '~' -> '-', other non-ASCII dropped
    static std::string ToGameText(const std::string& text);

    // a story launcher asks CAN_PLAYER_START_MISSION while this player stands in its marker and the coop rules say no:
    // when the mission it would start next only starts at some hours, shows the game's own "come back at..." text
    // (MTIMEx, what the launcher prints after the check this player never reaches)
    static void OnLauncherAsked(CRunningScript* pLauncher);
};
