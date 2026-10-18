#pragma once

// after the host saves the game, the savegame goes to the server: it is the story progress
// that the launcher downloads for everyone (see server/src/CStorySave.cpp)
class CStorySync
{
public:
    static void InjectHooks();
};
