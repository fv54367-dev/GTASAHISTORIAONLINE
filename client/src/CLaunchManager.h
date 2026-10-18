#pragma once

class CMenuManager;

// command line given by our launcher:
//   -connect <ip>[:port]  -nick <name>  -autoload story|new|slot<1-8>
// the game then skips the menus and connects (the server's story savegame is CoopAndreas\coopstory.b)
class CLaunchManager
{
public:
    enum class eAutoStart
    {
        NONE,
        STORY,
        NEW_GAME,
        SLOT
    };

    static void CollectCommandLineArgs();
    static void ApplyOverrides();  // after the config file was read
    static void ProcessAutoStart(CMenuManager* pMenu);

    static inline eAutoStart ms_eAutoStart = eAutoStart::NONE;
    static inline int ms_nAutoStartSlot = 0;
};
