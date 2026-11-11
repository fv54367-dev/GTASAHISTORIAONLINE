#include "stdafx.h"
#include "CMissionHints.h"
#include "CConfigLoader.h"

namespace
{
// Story missions with an hour window, from the decompiled launchers (scm/scripts/*.txt): each one checks the hour only
// after Player.CanStartMission, and prints MTIMEx (Text.PrintNow, 1000 ms, flag 1) when it is outside. nOffset is the
// byte offset of the launcher's chain counter in ScriptSpace (same table as CMissionMode).
struct SHourGate
{
    const char* szLauncher;
    int nOffset;
    int nCounter;
    int nFrom;  // the mission starts from this hour...
    int nTo;    // ...until this one (exclusive); nFrom > nTo wraps over midnight
    const char* szKey;
    int nExtraOffset;  // a second counter the launcher also requires (-1 = none)
    int nExtraValue;
    int nStatAbove;    // WUZI: the hour is checked only with this stat above 50 (-1 = none)
};

const SHourGate s_aGates[] = {
    {"RYDER", 1812, 0, 12, 20, "MTIME6", -1, 0, -1},   // Home Invasion
    {"STRAP", 1820, 0, 22, 6, "MTIME5", -1, 0, -1},    // Life's a Beach
    {"STRAP", 1820, 2, 12, 5, "MTIME2", -1, 0, -1},    // Management Issues
    {"STRAP", 1820, 4, 20, 6, "MTIME1", -1, 0, -1},    // House Party
    {"SWEET", 1808, 8, 9, 17, "MTIME3", -1, 0, -1},    // Los Sepulcros (the launcher also needs a group member: not checked)
    {"SYND", 2180, 6, 20, 6, "MTIME1", 2184, 2, -1},   // Ice Cold Killa
    {"WUZI", 2172, 3, 20, 6, "MTIME1", -1, 0, 225},    // Amphibious Assault
    {"DESERT", 2372, 7, 20, 6, "MTIME1", -1, 0, -1},   // Black Project
    {"HEIST", 2400, 4, 20, 6, "MTIME1", -1, 0, -1},    // Up, Up and Away!
};

int ReadCounter(int offset)
{
    return *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[offset]);
}
}

bool CMissionHints::Enabled()
{
    return CConfigLoader::ms_bNativeHints;
}

void CMissionHints::Help(const std::string& text)
{
    if (!Enabled() || text.empty())
        return;

    static char szHelp[200];
    static std::string lastText;
    static DWORD lastTick = 0;
    const DWORD now = GetTickCount();
    if (text == lastText && now - lastTick < 2000)
        return;
    lastText = text;
    lastTick = now;

    size_t n = 0;
    for (unsigned char c : text)
    {
        if (n + 1 >= sizeof(szHelp))
            break;
        szHelp[n++] = (c == '~' || c >= 0x80) ? ((c == '~') ? '-' : '?') : static_cast<char>(c);
    }
    szHelp[n] = 0;
    CHud::SetHelpMessage(szHelp, true, false, false);
}

void CMissionHints::OnLauncherAsked(CRunningScript* pLauncher)
{
    if (!Enabled() || pLauncher == nullptr)
        return;

    for (const SHourGate& gate : s_aGates)
    {
        if (_strnicmp(pLauncher->m_szName, gate.szLauncher, 8) != 0 || ReadCounter(gate.nOffset) != gate.nCounter)
            continue;
        if (gate.nExtraOffset >= 0 && ReadCounter(gate.nExtraOffset) != gate.nExtraValue)
            continue;
        if (gate.nStatAbove >= 0 && CStats::GetStatValue(static_cast<eStats>(gate.nStatAbove)) <= 50.0f)
            continue;

        const int hour = CClock::ms_nGameClockHours;
        const bool bOpen = gate.nFrom < gate.nTo ? (hour >= gate.nFrom && hour < gate.nTo) : (hour >= gate.nFrom || hour < gate.nTo);
        if (bOpen)
            return;

        // the launcher prints it every loop while the player stands in the marker (1 s on screen)
        static DWORD nLastTick = 0;
        const DWORD now = GetTickCount();
        if (now - nLastTick < 300)
            return;
        nLastTick = now;

        char* szText = TheText.Get(gate.szKey);
        if (szText != nullptr)
            CMessages::AddMessageJumpQ(szText, 1000, 1, false);
        return;
    }
}
