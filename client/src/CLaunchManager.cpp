#include "stdafx.h"
#include <CLaunchManager.h>
#include <CMenuManager.h>
#include <CGenericGameStorage.h>

char* Encrypt(const char* id) {
    int length = std::strlen(id);

    char* stringBuilder = new char[11];
    std::memset(stringBuilder, 0, 11);
    int builderIndex = 0;

    for (int i = 0; i < length - 1; i += 2) 
    {
        int temp = id[i] + id[i + 1] + id[length - 1 - i];
        temp %= 256;

        if (temp % 3 == 0) 
        {
            stringBuilder[builderIndex++] = (char)((temp % 10) + '0');
        }
        else if (temp % 3 == 1) 
        {
            stringBuilder[builderIndex++] = (char)((temp % 26) + 'a');
        }
        else 
        {
            stringBuilder[builderIndex++] = (char)((temp % 26) + 'A');
        }
    }

    int halfLength = builderIndex / 2;

    for (int i = 1; i < length - 1 && builderIndex < 10; i++) 
    {
        int temp = id[i] + id[i + 1] + id[length - 1 - i];
        temp += stringBuilder[i / 2] + stringBuilder[halfLength] + stringBuilder[temp % builderIndex];

        if (temp % 3 == 0) 
        {
            stringBuilder[builderIndex++] = (char)((temp % 10) + '0');
        }
        else if (temp % 3 == 1) 
        {
            stringBuilder[builderIndex++] = (char)((temp % 26) + 'a');
        }
        else 
        {
            stringBuilder[builderIndex++] = (char)((temp % 26) + 'A');
        }
    }

    stringBuilder[builderIndex] = '\0';

    return stringBuilder;
}

static char ms_szConnectIp[129] = "";
static unsigned short ms_nConnectPort = 0;
static char ms_szNick[Config::MAX_NICKNAME_LENGTH + 1] = "";

void CLaunchManager::CollectCommandLineArgs()
{
    // strtok writes into the buffer: work on a copy, not on the process command line
    std::string commandLine = GetCommandLineA();
    std::vector<char*> args;
    for (char* token = strtok(commandLine.data(), " "); token != NULL && args.size() < 200; token = strtok(NULL, " "))
    {
        args.push_back(token);
    }
    int argc = (int)args.size();

    // the game must not see our arguments (it quits on them): cut the real command line down to the exe path,
    // as the original in-place strtok did. CTestMode::EarlyInit already read the full line.
    for (char* token = strtok(GetCommandLineA(), " "); token != NULL; token = strtok(NULL, " "))
    {
    }

    char serial[11] = "";
    char id[9] = "";

    for (int i = 0; i < argc; ++i) {
        if (strcmp(args[i], "-serial") == 0 && (i + 1) < argc) {
            strncpy(serial, args[i + 1], 10);
            serial[10] = '\0';
        }
        if (strcmp(args[i], "-id") == 0 && (i + 1) < argc) {
            strncpy(id, args[i + 1], 8);
            id[8] = '\0';
        }
        // -connect <ip>[:port]  -nick <name>  -autoload new|slot<1-8> (used by PROBAR_SOLO.bat)
        if (strcmp(args[i], "-connect") == 0 && (i + 1) < argc) {
            std::string ip = args[i + 1];
            size_t colon = ip.find(':');
            if (colon != std::string::npos)
            {
                ms_nConnectPort = (unsigned short)atoi(ip.c_str() + colon + 1);
                ip.resize(colon);
            }
            strncpy_s(ms_szConnectIp, ip.c_str(), sizeof(ms_szConnectIp) - 1);
        }
        if (strcmp(args[i], "-nick") == 0 && (i + 1) < argc) {
            strncpy_s(ms_szNick, args[i + 1], sizeof(ms_szNick) - 1);
        }
        if (strcmp(args[i], "-autoload") == 0 && (i + 1) < argc) {
            std::string value = args[i + 1];
            if (value == "new")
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

    char* encrypted = Encrypt(id);

    if (!serial[0] || !id[0] || strcmp(encrypted, serial) != 0)
    {
        MessageBoxA(0, "You have entered an incorrect serial key, please check that you have entered it correctly.\n\nFollow the instructions in the launcher.", "Failed to verify CoopAndreas serial key", MB_OK | MB_ICONERROR);
        ExitProcess(0);
        // crash the game
        *(ushort*)0xDEAD = 0xDEAD;
    }

    delete[] encrypted;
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

// what the load screen does after confirming a slot (see 0x578EEA)
static bool StartLoadingSlot(CMenuManager* pMenu, int slot)
{
    if (!CGenericGameStorage::CheckSlotDataValid(slot, false))
        return false;

    uint8_t* pMenuBytes = reinterpret_cast<uint8_t*>(pMenu);
    pMenuBytes[0x15F] = (uint8_t)slot;  // selected slot
    if (!pMenu->m_bGameNotLoaded)
        pMenu->DoSettingsBeforeStartingAGame();
    pMenuBytes[0x32] = 1;     // m_bShutDownFrontEndRequested
    *(uint8_t*)0xB72910 = 0;  // CGame::bMissionPackGame
    pMenu->m_bWantToLoad = true;
    return true;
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

    // if the slot can't be loaded the menu stays and the player picks a game by hand
    if (mode == eAutoStart::SLOT)
        StartLoadingSlot(pMenu, ms_nAutoStartSlot);
    else if (mode == eAutoStart::NEW_GAME)
        StartNewGame(pMenu);
}
