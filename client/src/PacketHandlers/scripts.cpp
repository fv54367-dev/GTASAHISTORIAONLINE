#include "network/packets/scripts.h"
#include "network/packet_types.h"
#include "stdafx.h"
#include <CNetworkCheckpoint.h>
#include <CNetworkEntityBlip.h>
#include <CEntryExitMarkerSync.h>
#include <COpCodeSync.h>
#include <CUserDisplay.h>
#include <CTaskSequenceSync.h>

PACKET_HANDLER(ePacketType::ON_MISSION_FLAG_SYNC, Packets::Scripts::OnMissionFlagSync* pOnMissionFlagSync)
{
	if (CLocalPlayer::m_bIsHost)
		return;

	if (COpCodeSync::IsLocalMissionRunning())
		return; // playing an individual mission

	if (CTheScripts::OnAMissionFlag)
	{
        bool bWasOnMission = (bool)CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag];
		CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] = pOnMissionFlagSync->bOnMission;
        if (bWasOnMission && pOnMissionFlagSync->bOnMission == false)
		{
			// cleanup
			CNetworkCheckpoint::Remove();
			CNetworkEntityBlip::ClearEntityBlips();
			TheCamera.SetWideScreenOff();
			CPad::GetPad(0)->SetDrunkInputDelay(0);
			CPad::GetPad(0)->DisablePlayerControls = 0;
			CPad::GetPad(0)->bApplyBrakes = 0;
			CPad::GetPad(0)->bDisablePlayerEnterCar = 0;
			CPad::GetPad(0)->bDisablePlayerDuck = 0;
			CPad::GetPad(0)->bDisablePlayerFireWeapon = 0;
			CPad::GetPad(0)->bDisablePlayerFireWeaponWithL1 = 0;
			CPad::GetPad(0)->bDisablePlayerCycleWeapon = 0;
			CPad::GetPad(0)->bDisablePlayerJump = 0;
			CPad::GetPad(0)->bDisablePlayerDisplayVitalStats = 0;
			CDraw::FadeValue = 0;
		}
	}
}

PACKET_HANDLER(ePacketType::ENEX_SYNC, Packets::Scripts::EnExSync* pEnExSync)
{
	if (CLocalPlayer::m_bIsHost)
		return;

	CEntryExitMarkerSync::Receive(*pEnExSync);
}

PACKET_HANDLER(ePacketType::ADD_MESSAGE_GXT, Packets::Scripts::AddMessageGXT* pAddMessageGXT)
{
	if (CLocalPlayer::m_bIsHost)
		return;

	char gxt[8];
	strncpy_s(gxt, pAddMessageGXT->gxt, 8);
	gxt[7] = '\0';

	if (pAddMessageGXT->type == Packets::Scripts::AddMessageGXT::eGXTMsgType::sync_COMMAND_PRINT)
	{
		Command<Commands::PRINT>(gxt, pAddMessageGXT->time, pAddMessageGXT->flag);
	}
	else if (pAddMessageGXT->type == Packets::Scripts::AddMessageGXT::eGXTMsgType::sync_COMMAND_PRINT_BIG)
	{
		Command<Commands::PRINT_BIG>(gxt, pAddMessageGXT->time, pAddMessageGXT->flag);
	}
	else if (pAddMessageGXT->type == Packets::Scripts::AddMessageGXT::eGXTMsgType::sync_COMMAND_PRINT_NOW)
	{
		Command<Commands::PRINT_NOW>(gxt, pAddMessageGXT->time, pAddMessageGXT->flag);
	}
	else if (pAddMessageGXT->type == Packets::Scripts::AddMessageGXT::eGXTMsgType::sync_COMMAND_PRINT_HELP)
	{
		Command<Commands::PRINT_HELP>(gxt);
	}
	//CChat::AddMessage("%s %d %d %d", gxt, pAddMessageGXT->type, pAddMessageGXT->time, pAddMessageGXT->flag);
}

PACKET_HANDLER(ePacketType::REMOVE_MESSAGE_GXT, Packets::Scripts::RemoveMessageGXT* pRemoveMessageGXT)
{
	if (CLocalPlayer::m_bIsHost)
		return;

	char gxt[8];
	strncpy_s(gxt, pRemoveMessageGXT->gxt, 8);
	gxt[7] = '\0';

	Command<Commands::CLEAR_THIS_PRINT>(gxt);
	Command<Commands::CLEAR_THIS_BIG_PRINT>(gxt);
}

#if 0 // controlled with SCM
PACKET_HANDLER(ePacketType::START_CUTSCENE, Packets::Scripts::StartCutscene* pStartCutscene)
{
	if (CCutsceneMgr::ms_cutsceneLoadStatus == 2)
	{
		CCutsceneMgr::FinishCutscene();
		CCutsceneMgr::DeleteCutsceneData();
	}
	if (CCutsceneMgr::ms_cutsceneLoadStatus != 2)
	{
		CCutsceneMgr::LoadCutsceneData(pStartCutscene->name);
	}
	CGame::currArea = pStartCutscene->currArea;
	CCutsceneMgr::StartCutscene();
}

PACKET_HANDLER(ePacketType::SKIP_CUTSCENE, Packets::Scripts::SkipCutscene* pSkipCutscene)
{
	CHud::m_BigMessage[1][0] = 0;
	CCutsceneMgr::ms_wasCutsceneSkipped = 1;
	CCutsceneMgr::FinishCutscene();
}
#endif

PACKET_HANDLER(ePacketType::PLAY_MISSION_AUDIO, Packets::Scripts::PlayMissionAudio* pPlayMissionAudio)
{	
	if (CLocalPlayer::m_bIsHost)
		return;

	plugin::CallMethod<0x507290>(&AudioEngine, pPlayMissionAudio->slotid, pPlayMissionAudio->audioid); // CAudioEngine__PreloadMissionAudio
	COpCodeSync::ms_abLoadingMissionAudio[pPlayMissionAudio->slotid] = true;
}

PACKET_HANDLER(ePacketType::TELEPORT_PLAYER_SCRIPTED, Packets::Scripts::TeleportPlayerScripted* pTeleportPlayerScripted)
{
	auto pPlayerPed = FindPlayerPed(0);
	if (pPlayerPed == nullptr)
		return;
	pPlayerPed->Teleport(pTeleportPlayerScripted->pos, false);
	pPlayerPed->m_fCurrentRotation = pTeleportPlayerScripted->heading.m_angle;
	pPlayerPed->m_fAimingRotation = pTeleportPlayerScripted->heading.m_angle;
	pPlayerPed->SetHeading(pTeleportPlayerScripted->heading.m_angle);
	pPlayerPed->UpdateRwMatrix();
}

static void ApplyOddjobReward(Packets::Scripts::OddjobReward* pPacket)
{
	if (pPacket->playerid != CNetworkPlayerManager::m_localPlayerId)
		return;

	int* pDone = nullptr;
	if (pPacket->doneFlagOffset >= 0)
		pDone = (int*)&CTheScripts::ScriptSpace[pPacket->doneFlagOffset];

	if (pDone && *pDone != 0)
		return;

	CPlayerInfo& info = CWorld::Players[0];
	CPlayerPed* ped = FindPlayerPed(0);

	switch (pPacket->rewardId)
	{
	case 1:
		info.m_nMaxArmour += 50;
		if (ped)
			ped->m_fArmour = (float)info.m_nMaxArmour;
		break;
	case 2:
		info.m_bDoesNotGetTired = true;
		break;
	case 3:
		info.m_bFireProof = true;
		break;
	default:
		return;
	}

	CStats::IncrementStat(STAT_PROGRESS_MADE, 1.0f);
	if (pDone)
		*pDone = 1;
	CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Reward unlocked!");
}

PACKET_HANDLER(ePacketType::ONSCREEN_TIMER_SYNC, Packets::Scripts::OnscreenTimerSync* pOnscreenTimerSync)
{
    static bool bClockFromNetwork = false;
    static uint32_t networkClockVarId = 0;

    if (CLocalPlayer::m_bIsHost)
        return;

    COnscreenTimer& timer = CUserDisplay::OnscnTimer;

    if (!pOnscreenTimerSync->enabled)
    {
        if (bClockFromNetwork && timer.m_Clock.m_nVarId == networkClockVarId)
            timer.ClearClock(networkClockVarId);

        bClockFromNetwork = false;
        return;
    }

    // playing an individual mission, don't touch its globals or clock
    if (COpCodeSync::IsLocalMissionRunning())
        return;

    if (pOnscreenTimerSync->varOffset <= 0 || pOnscreenTimerSync->varOffset % sizeof(int) != 0)
        return;

    // a clock that isn't ours is on screen
    if (timer.m_Clock.m_nVarId != 0 && !bClockFromNetwork)
        return;

    *(int*)&CTheScripts::ScriptSpace[pOnscreenTimerSync->varOffset] = pOnscreenTimerSync->value;

    if (!bClockFromNetwork || timer.m_Clock.m_nVarId != (uint32_t)pOnscreenTimerSync->varOffset)
    {
        if (bClockFromNetwork && timer.m_Clock.m_nVarId == networkClockVarId)
            timer.ClearClock(networkClockVarId);

        timer.AddClock(pOnscreenTimerSync->varOffset, pOnscreenTimerSync->textKey, pOnscreenTimerSync->direction != 0);
        networkClockVarId = pOnscreenTimerSync->varOffset;
        bClockFromNetwork = true;
    }

    timer.m_bPaused = pOnscreenTimerSync->paused;
}

PACKET_HANDLER(ePacketType::ODDJOB_REWARD, Packets::Scripts::OddjobReward* pOddjobReward)
{
	ApplyOddjobReward(pOddjobReward);
}

PACKET_HANDLER(ePacketType::OPCODE_SYNC, Packets::Scripts::OpCodeSync* pOpCodeSync)
{
	/*if (CLocalPlayer::m_bIsHost)
		return;*/

	COpCodeSync::HandlePacket(pOpCodeSync->buffer, pOpCodeSync->size);
}


PACKET_HANDLER(ePacketType::PERFORM_TASK_SEQUENCE, Packets::Scripts::PerformTaskSequence* pPerformTaskSequence)
{
	CTaskSequenceSync::HandlePacket(pPerformTaskSequence->buffer, pPerformTaskSequence->size);
}
