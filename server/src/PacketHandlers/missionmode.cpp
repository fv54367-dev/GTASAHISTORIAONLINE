#include "network/packet_types.h"
#include "network/packets/scripts.h"
#include "stdafx.h"
#include "CCoopMission.h"

PACKET_HANDLER(ePacketType::PLAYER_MISSION_MODE, Packets::Scripts::PlayerMissionMode* pMode, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer == nullptr)
        return;

    // everybody learns how this player plays the missions (the client sends it again when somebody joins)
    pMode->playerId = pNetworkPlayer->m_playerId;
    GetPacketFactory().SendToAll(*pMode, pNetworkPlayer);
}

// the progress of a coop story mission that was passed: only the script authority tells the others
PACKET_HANDLER(ePacketType::STORY_PROGRESS_SYNC, Packets::Scripts::StoryProgressSync* pProgress, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer == nullptr || !CCoopMission::IsScriptAuthority(pNetworkPlayer))
        return;

    GetPacketFactory().SendToAll(*pProgress, pNetworkPlayer);
}
