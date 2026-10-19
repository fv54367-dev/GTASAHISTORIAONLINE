#include "network/packets/scripts.h"
#include "network/packets/players.h"
#include "network/packet_types.h"
#include "stdafx.h"
#include "CSaveManager.h"

PACKET_HANDLER(ePacketType::ON_MISSION_FLAG_SYNC, Packets::Scripts::OnMissionFlagSync* pOnMissionFlagSync,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        // E: remember whether the host is in a coop mission; his leaving then aborts it, and his finishing it
        // triggers a save of everyone
        if (pNetworkPlayer->m_bOnMission != pOnMissionFlagSync->bOnMission)
        {
            pNetworkPlayer->m_bOnMission = pOnMissionFlagSync->bOnMission;

            if (!pOnMissionFlagSync->bOnMission)
            {
                CSaveManager::RequestSaveAll(nullptr);
            }
        }

        GetPacketFactory().SendToAll(*pOnMissionFlagSync, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::SAVE_ALL_REQUEST, Packets::Players::SaveAllRequest* pSaveAllRequest,
    CNetworkPlayer* pNetworkPlayer)
{
    CSaveManager::RequestSaveAll(pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::LAUNCH_MISSION_LOCAL, Packets::Scripts::LaunchMissionLocal* pLaunchMissionLocal,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        GetPacketFactory().SendToAll(*pLaunchMissionLocal, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::MINIGAME_VS_SCORE, Packets::Scripts::MinigameVsScore* pMinigameVsScore,
    CNetworkPlayer* pNetworkPlayer)
{
    pMinigameVsScore->playerid = pNetworkPlayer->m_playerId;
    GetPacketFactory().SendToAll(*pMinigameVsScore, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::ENEX_SYNC, Packets::Scripts::EnExSync* pEnExSync, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        Packets::Scripts::g_lastEnExData = *pEnExSync;
        Packets::Scripts::g_lastEnExData.serverTime = 0;  // force recalculation

        Packets::Scripts::g_pLastEnExPlayerOwner = pNetworkPlayer;

        GetPacketFactory().SendToAll(*pEnExSync, pNetworkPlayer);
    }
}

PACKET_HANDLER(
    ePacketType::ADD_MESSAGE_GXT, Packets::Scripts::AddMessageGXT* pAddMessageGXT, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pAddMessageGXT->forWhoPlayerId))
        {
            GetPacketFactory().Send(*pAddMessageGXT, pTargetPlayer);
        }
    }
}

PACKET_HANDLER(ePacketType::REMOVE_MESSAGE_GXT, Packets::Scripts::RemoveMessageGXT* pRemoveMessageGXT,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pRemoveMessageGXT->forWhoPlayerId))
        {
            GetPacketFactory().Send(*pRemoveMessageGXT, pTargetPlayer);
        }
    }
}

#if 0  // controlled with SCM
PACKET_HANDLER(ePacketType::START_CUTSCENE, Packets::Scripts::StartCutscene* pStartCutscene, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        GetPacketFactory().SendToAll(*pStartCutscene, pNetworkPlayer);
    }
}

#endif

PACKET_HANDLER(ePacketType::SKIP_CUTSCENE, Packets::Scripts::SkipCutscene* pSkipCutscene, CNetworkPlayer* pNetworkPlayer)
{
    // only the host decides when the scene is skipped, the rest are votes
    if (pSkipCutscene->skipNow && !pNetworkPlayer->m_bIsHost)
        return;

    pSkipCutscene->senderPlayerid = pNetworkPlayer->m_playerId;
    GetPacketFactory().SendToAll(*pSkipCutscene, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::PLAY_MISSION_AUDIO, Packets::Scripts::PlayMissionAudio* pPlayMissionAudio,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        GetPacketFactory().SendToAll(*pPlayMissionAudio, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::TELEPORT_PLAYER_SCRIPTED, Packets::Scripts::TeleportPlayerScripted* pTeleportPlayerScripted,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pTeleportPlayerScripted->playerid))
        {
            GetPacketFactory().Send(*pTeleportPlayerScripted, pTargetPlayer);
        }
    }
}

PACKET_HANDLER(ePacketType::PUT_IN_VEHICLE_SCRIPTED, Packets::Scripts::PutInVehicleScripted* pPutInVehicleScripted,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pPutInVehicleScripted->playerid))
        {
            GetPacketFactory().Send(*pPutInVehicleScripted, pTargetPlayer);
        }
    }
}

PACKET_HANDLER(ePacketType::ODDJOB_REWARD, Packets::Scripts::OddjobReward* pOddjobReward,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pOddjobReward->playerid))
        {
            GetPacketFactory().Send(*pOddjobReward, pTargetPlayer);
        }
    }
}

PACKET_HANDLER(ePacketType::ONSCREEN_TIMER_SYNC, Packets::Scripts::OnscreenTimerSync* pOnscreenTimerSync,
    CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer->m_bIsHost)
    {
        GetPacketFactory().SendToAll(*pOnscreenTimerSync, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::CAMERA_MIRROR, Packets::Scripts::CameraMirror* pCameraMirror,
    CNetworkPlayer* pNetworkPlayer)
{
    // only the host's camera defines the scene, clients just receive it
    if (pNetworkPlayer->m_bIsHost)
    {
        GetPacketFactory().SendToAll(*pCameraMirror, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::OPCODE_SYNC, Packets::Scripts::OpCodeSync* pOpCodeSync, CNetworkPlayer* pNetworkPlayer)
{
    GetPacketFactory().SendToAll(*pOpCodeSync, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::PERFORM_TASK_SEQUENCE, Packets::Scripts::PerformTaskSequence* pPerformTaskSequence, CNetworkPlayer* pNetworkPlayer)
{
    ids::WritePlayerId(&pPerformTaskSequence->buffer[0], pNetworkPlayer->m_playerId);
    GetPacketFactory().SendToAll(*pPerformTaskSequence, pNetworkPlayer);
}
