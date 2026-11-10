#include "network/packets/scripts.h"
#include "network/packets/players.h"
#include "network/packet_types.h"
#include "stdafx.h"
#include "CCoopMission.h"
#include "CSaveManager.h"

PACKET_HANDLER(ePacketType::MISSION_PLAYER_EQUIPMENT, Packets::Scripts::MissionPlayerEquipment* packet,
    CNetworkPlayer* pNetworkPlayer)
{
    if (!CCoopMission::IsScriptAuthority(pNetworkPlayer))
        return;
    auto target = CNetworkPlayerManager::GetPlayer(packet->playerid);
    if (target && target != pNetworkPlayer && CCoopMission::CanReceiveMissionPacket(target))
        GetPacketFactory().Send(*packet, target);
}

PACKET_HANDLER(ePacketType::MISSION_SCRIPTED_EXIT, Packets::Scripts::MissionScriptedExit* packet,
    CNetworkPlayer* pNetworkPlayer)
{
    if (!CCoopMission::IsScriptAuthority(pNetworkPlayer) || !pNetworkPlayer->m_bOnMission)
        return;
    auto target = CNetworkPlayerManager::GetPlayer(packet->playerid);
    if (target && target != pNetworkPlayer && CCoopMission::CanReceiveMissionPacket(target))
        GetPacketFactory().Send(*packet, target);
}

PACKET_HANDLER(ePacketType::ON_MISSION_FLAG_SYNC, Packets::Scripts::OnMissionFlagSync* pOnMissionFlagSync,
    CNetworkPlayer* pNetworkPlayer)
{
    // F: the owner of a coop side mission is the script authority while it runs, otherwise it is the host
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        // E: remember whether the host is in a coop mission; his leaving then aborts it, and his finishing it
        // triggers a save of everyone
        if (pNetworkPlayer->m_bOnMission != pOnMissionFlagSync->bOnMission)
        {
            pNetworkPlayer->m_bOnMission = pOnMissionFlagSync->bOnMission;

            if (!pOnMissionFlagSync->bOnMission)
            {
                // E: the end of the host's mission triggers a save of everyone (a coop side mission owned by another
                // player does not: money and progress stay per player)
                if (pNetworkPlayer->m_bIsHost)
                {
                    CSaveManager::RequestSaveAll(nullptr);
                }
            }
        }

        // F: with a coop mission running only its participants get the mission state
        CCoopMission::Relay(*pOnMissionFlagSync, pNetworkPlayer, pNetworkPlayer);

        if (!pOnMissionFlagSync->bOnMission)
            CCoopMission::ClearLatePlayers();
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
    // story missions launched on every client stay with the host (a coop side mission does not own them). With the mission
    // lock an individual mission is played only by who started it, so it is not launched on the others
    if (pNetworkPlayer->m_bIsHost && !CConfigManager::GetConfigMissionLock())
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

PACKET_HANDLER(ePacketType::RACE_VS_LOBBY, Packets::Scripts::RaceVsLobby* pRaceVsLobby, CNetworkPlayer* pNetworkPlayer)
{
    pRaceVsLobby->playerid = pNetworkPlayer->m_playerId;
    GetPacketFactory().SendToAll(*pRaceVsLobby, pNetworkPlayer);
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
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pAddMessageGXT->forWhoPlayerId))
        {
            // F: a non-participant gets nothing from a coop mission
            if (CCoopMission::CanReceiveMissionPacket(pTargetPlayer))
            {
                GetPacketFactory().Send(*pAddMessageGXT, pTargetPlayer);
            }
        }
    }
}

PACKET_HANDLER(ePacketType::REMOVE_MESSAGE_GXT, Packets::Scripts::RemoveMessageGXT* pRemoveMessageGXT,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pRemoveMessageGXT->forWhoPlayerId))
        {
            if (CCoopMission::CanReceiveMissionPacket(pTargetPlayer))
            {
                GetPacketFactory().Send(*pRemoveMessageGXT, pTargetPlayer);
            }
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
    // only the script authority decides when the scene is skipped, the rest are votes
    if (pSkipCutscene->skipNow && !CCoopMission::IsScriptAuthority(pNetworkPlayer))
        return;

    pSkipCutscene->senderPlayerid = pNetworkPlayer->m_playerId;
    CCoopMission::Relay(*pSkipCutscene, pNetworkPlayer, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::PLAY_MISSION_AUDIO, Packets::Scripts::PlayMissionAudio* pPlayMissionAudio,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        CCoopMission::Relay(*pPlayMissionAudio, pNetworkPlayer, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::TELEPORT_PLAYER_SCRIPTED, Packets::Scripts::TeleportPlayerScripted* pTeleportPlayerScripted,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pTeleportPlayerScripted->playerid))
        {
            if (CCoopMission::CanReceiveMissionPacket(pTargetPlayer))
            {
                GetPacketFactory().Send(*pTeleportPlayerScripted, pTargetPlayer);
            }
        }
    }
}

PACKET_HANDLER(ePacketType::PUT_IN_VEHICLE_SCRIPTED, Packets::Scripts::PutInVehicleScripted* pPutInVehicleScripted,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pPutInVehicleScripted->playerid))
        {
            if (CCoopMission::CanReceiveMissionPacket(pTargetPlayer))
            {
                GetPacketFactory().Send(*pPutInVehicleScripted, pTargetPlayer);
            }
        }
    }
}

PACKET_HANDLER(ePacketType::ODDJOB_REWARD, Packets::Scripts::OddjobReward* pOddjobReward,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        if (auto pTargetPlayer = CNetworkPlayerManager::GetPlayer(pOddjobReward->playerid))
        {
            if (CCoopMission::CanReceiveMissionPacket(pTargetPlayer))
            {
                GetPacketFactory().Send(*pOddjobReward, pTargetPlayer);
            }
        }
    }
}

PACKET_HANDLER(ePacketType::ONSCREEN_TIMER_SYNC, Packets::Scripts::OnscreenTimerSync* pOnscreenTimerSync,
    CNetworkPlayer* pNetworkPlayer)
{
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        CCoopMission::Relay(*pOnscreenTimerSync, pNetworkPlayer, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::CAMERA_MIRROR, Packets::Scripts::CameraMirror* pCameraMirror,
    CNetworkPlayer* pNetworkPlayer)
{
    // only the script authority's camera defines the scene, clients just receive it
    if (CCoopMission::IsScriptAuthority(pNetworkPlayer))
    {
        CCoopMission::Relay(*pCameraMirror, pNetworkPlayer, pNetworkPlayer);
    }
}

PACKET_HANDLER(ePacketType::OPCODE_SYNC, Packets::Scripts::OpCodeSync* pOpCodeSync, CNetworkPlayer* pNetworkPlayer)
{
    // F: the owner of a coop mission syncs only to its participants; the host's story missions go to everyone
    CCoopMission::Relay(*pOpCodeSync, pNetworkPlayer, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::PERFORM_TASK_SEQUENCE, Packets::Scripts::PerformTaskSequence* pPerformTaskSequence, CNetworkPlayer* pNetworkPlayer)
{
    ids::WritePlayerId(&pPerformTaskSequence->buffer[0], pNetworkPlayer->m_playerId);
    GetPacketFactory().SendToAll(*pPerformTaskSequence, pNetworkPlayer);
}

PACKET_HANDLER(ePacketType::COOP_LOWRIDER, Packets::Scripts::CoopLowrider* packet, CNetworkPlayer* sender)
{
    auto owner = CNetworkPlayerManager::GetPlayer(packet->owner);
    if (!owner || !owner->m_bOnMission || !owner->m_bVanillaScripts ||
        !CCoopMission::IsScriptAuthority(owner) || !CCoopMission::CanReceiveMissionPacket(sender))
        return;
    packet->sender = sender->m_playerId;
    if (packet->action <= Packets::Scripts::CoopLowrider::TIME)
    {
        if (sender == owner)
            CCoopMission::Relay(*packet, owner, owner);
    }
    else if (sender != owner && !sender->m_bIndividualMode && sender->m_nAreaCode == owner->m_nAreaCode)
        GetPacketFactory().Send(*packet, owner);
}
