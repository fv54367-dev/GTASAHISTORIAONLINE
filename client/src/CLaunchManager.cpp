#include "stdafx.h"
#include <CLaunchManager.h>
#include <CMenuManager.h>
#include <CGenericGameStorage.h>

static char ms_szConnectIp[129] = "";
static unsigned short ms_nConnectPort = 0;
static char ms_szNick[Config::MAX_NICKNAME_LENGTH + 1] = "";

void CLaunchManager::CollectCommandLineArgs()
{
    // strtok writes into the buffer, don't touch the process command line
    std::string commandLine = GetCommandLineA();
    std::vector<std::string> args;
    for (char* token = strtok(commandLine.data(), " "); token; token = strtok(nullptr, " "))
    {
        args.emplace_back(token);
    }

    for (size_t i = 0; i + 1 < args.size(); ++i)
    {
        const std::string& arg = args[i];
        const std::string& value = args[i + 1];

        if (arg == "-connect")
        {
            std::string ip = value;
            size_t colon = ip.find(':');
            if (colon != std::string::npos)
            {
                ms_nConnectPort = (unsigned short)atoi(ip.c_str() + colon + 1);
                ip.resize(colon);
            }
            strncpy_s(ms_szConnectIp, ip.c_str(), sizeof(ms_szConnectIp) - 1);
        }
        else if (arg == "-nick")
        {
            strncpy_s(ms_szNick, value.c_str(), sizeof(ms_szNick) - 1);
        }
        else if (arg == "-autoload")
        {
            if (value == "story")
                ms_eAutoStart = eAutoStart::STORY;
            else if (value == "new")
                ms_eAutoStart = eAutoStart::NEW_GAME;
            else if (value.rfind("slot", 0) == 0)
            {
                int slot = atoi(value.c_str() + 4);
                if (slot >= 1 && slot <= 8)
                {
                    ms_eAutoStart = eAutoStart::SLOT;
                    ms_nAutoStartSlot = slot - 1;
                }
            }
        }
    }

    // without a server there is nothing to start into
    if (!ms_szConnectIp[0])
        ms_eAutoStart = eAutoStart::NONE;
}

void CLaunchManager::ApplyOverrides()
{
    if (!ms_szConnectIp[0])
        return;

    strncpy_s(CNetwork::m_IpAddress, ms_szConnectIp, sizeof(CNetwork::m_IpAddress) - 1);
    if (ms_nConnectPort)
        CNetwork::m_nPort = ms_nConnectPort;
    if (ms_szNick[0])
        strncpy_s(CLocalPlayer::m_Name, ms_szNick, sizeof(CLocalPlayer::m_Name) - 1);

    CConfigLoader::Save();
}

static std::string GetGameDir()
{
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    char* lastSlash = strrchr(path, '\\');
    if (lastSlash)
        *lastSlash = '\0';
    return path;
}

// what the load screen does after confirming a slot (see 0x578EEA), with any file
static bool StartLoadingFile(CMenuManager* pMenu, const char* path, int slot)
{
    if (!plugin::CallAndReturn<bool, 0x5D1170, int, const char*>(slot, path))  // CGenericGameStorage::CheckDataNotCorrupt
        return false;

    plugin::Call<0x4090A0>();

    uint8_t* pMenuBytes = reinterpret_cast<uint8_t*>(pMenu);
    pMenuBytes[0x15F] = (uint8_t)slot;  // selected slot
    if (!pMenu->m_bGameNotLoaded)
        pMenu->DoSettingsBeforeStartingAGame();
    pMenuBytes[0x32] = 1;          // m_bShutDownFrontEndRequested
    *(uint8_t*)0xB72910 = 0;       // CGame::bMissionPackGame
    pMenu->m_bWantToLoad = true;
    return true;
}

static bool StartLoadingSlot(CMenuManager* pMenu, int slot)
{
    if (!CGenericGameStorage::CheckSlotDataValid(slot, false))
        return false;

    uint8_t* pMenuBytes = reinterpret_cast<uint8_t*>(pMenu);
    pMenuBytes[0x15F] = (uint8_t)slot;
    if (!pMenu->m_bGameNotLoaded)
        pMenu->DoSettingsBeforeStartingAGame();
    pMenuBytes[0x32] = 1;
    *(uint8_t*)0xB72910 = 0;
    pMenu->m_bWantToLoad = true;
    return true;
}

// the server's story is copied next to the savegames, the save loader only takes short absolute paths
static bool StartLoadingStory(CMenuManager* pMenu)
{
    std::string source = GetGameDir() + "\\CoopAndreas\\coopstory.b";
    std::string target = std::string((const char*)0xC92368) + "\\coopstory.b";  // gta_user_dir_path

    if (target.size() >= 100 || !CopyFileA(source.c_str(), target.c_str(), FALSE))
        return false;

    return StartLoadingFile(pMenu, target.c_str(), 0);
}

static void StartNewGame(CMenuManager* pMenu)
{
    *(uint8_t*)0xB72910 = 0;  // CGame::bMissionPackGame
    pMenu->DoSettingsBeforeStartingAGame();
    reinterpret_cast<uint8_t*>(pMenu)[0x32] = 1;
}

void CLaunchManager::ProcessAutoStart(CMenuManager* pMenu)
{
    static int frames = 0;

    if (ms_eAutoStart == eAutoStart::NONE || !pMenu->m_bGameNotLoaded || pMenu->m_nCurrentMenuPage != 0x22)
        return;

    // let the main menu settle first
    if (++frames < 30)
        return;

    eAutoStart mode = ms_eAutoStart;
    ms_eAutoStart = eAutoStart::NONE;

    bool started = false;
    switch (mode)
    {
        case eAutoStart::STORY:
            started = StartLoadingStory(pMenu);
            break;
        case eAutoStart::SLOT:
            started = StartLoadingSlot(pMenu, ms_nAutoStartSlot);
            break;
        case eAutoStart::NEW_GAME:
            StartNewGame(pMenu);
            started = true;
            break;
        default:
            break;
    }

    // couldn't load it: the menu stays, the player picks a game by hand
    (void)started;
}
