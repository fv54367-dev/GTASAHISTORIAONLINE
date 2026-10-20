#include "stdafx.h"
#include "CSaveMenu.h"
#include "COpCodeSync.h"
#include <CPickups.h>

static constexpr int OFFSET_CREATED_SAVE_BLIPS = 3536;
static constexpr int OFFSET_NUMBER_OF_SAVE_ICONS = 3540;
static constexpr int OFFSET_SAVE_PICKUP_0 = 3460;

static int& ScriptVar(int offset)
{
    return *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[offset]);
}

void CSaveMenu::Request()
{
    if (ms_bActive)
        return;

    CPlayerPed* pPlayer = FindPlayerPed(0);
    const bool bPlaying = pPlayer && pPlayer->m_fHealth > 0.0f && CWorld::Players[0].m_nPlayerState == PLAYERSTATE_PLAYING;
    if (!bPlaying)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No se puede guardar ahora.");
        return;
    }

    // the same conditions as the pickup: not in a mission, a cutscene or a menu
    if (CTheScripts::OnAMissionFlag != 0 && ScriptVar(CTheScripts::OnAMissionFlag) != 0)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No se puede guardar durante una mision.");
        return;
    }

    if (COpCodeSync::IsLocalMissionRunning() || CCutsceneMgr::ms_running || FrontEndMenuManager.m_bMenuActive)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No se puede guardar durante una mision, una cinematica o un menu.");
        return;
    }

    // what PSAVE1_923 does: the script is "on a mission" and without control while the menu is open
    if (CTheScripts::OnAMissionFlag != 0)
        ScriptVar(CTheScripts::OnAMissionFlag) = 1;
    Command<Commands::SET_PLAYER_CONTROL>(0, false);
    Command<Commands::ACTIVATE_SAVE_MENU>();

    ms_bActive = true;
    ms_nStartTick = GetTickCount();
}

void CSaveMenu::Finish()
{
    ms_bActive = false;

    // PSAVE1_1003: back to the game
    Command<Commands::DO_FADE>(500, 1);
    Command<Commands::RESTORE_CAMERA_JUMPCUT>();
    Command<Commands::SET_CAMERA_BEHIND_PLAYER>();
    Command<Commands::SET_PLAYER_CONTROL>(0, true);
    if (CTheScripts::OnAMissionFlag != 0)
        ScriptVar(CTheScripts::OnAMissionFlag) = 0;
}

void CSaveMenu::ProcessPickupWatchdog()
{
    const uint32_t now = GetTickCount();
    if (now - ms_nLastWatchdogTick < 1000)
        return;
    ms_nLastWatchdogTick = now;

    // only when the script believes the pickups exist and the game is not in a mission
    const int nIcons = ScriptVar(OFFSET_NUMBER_OF_SAVE_ICONS);
    if (ScriptVar(OFFSET_CREATED_SAVE_BLIPS) != 1 || nIcons < 13 || nIcons > 18 || CTheScripts::OnAMissionFlag == 0 ||
        ScriptVar(CTheScripts::OnAMissionFlag) != 0 || ms_bActive)
    {
        ms_nBadChecks = 0;
        return;
    }

    const int index = CPickups::GetActualPickupIndex(ScriptVar(OFFSET_SAVE_PICKUP_0));
    const bool bAlive = index != -1 && CPickups::aPickUps[index].m_nPickupType != PICKUP_NONE;
    if (bAlive)
    {
        ms_nBadChecks = 0;
        return;
    }

    // a few seconds in a row (a collected pickup is back in a moment): let PSAVE1 create them again
    if (++ms_nBadChecks >= 3)
    {
        ms_nBadChecks = 0;
        ScriptVar(OFFSET_CREATED_SAVE_BLIPS) = 0;
    }
}

void CSaveMenu::Process()
{
    ProcessPickupWatchdog();

    if (!ms_bActive)
        return;

    // Game.HasSaveGameFinished; a minute of margin for the player to choose the slot, then give up
    if (Command<Commands::HAS_SAVE_GAME_FINISHED>() || GetTickCount() - ms_nStartTick > 10 * 60 * 1000)
        Finish();
}

void CSaveMenu::Init()
{
    Events::gameProcessEvent.after += []
    {
        Process();
    };
}
