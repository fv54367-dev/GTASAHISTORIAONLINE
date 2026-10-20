#include "network/packet_types.h"
#include "network/packets/scripts.h"
#include "stdafx.h"

PACKET_HANDLER(ePacketType::PLAYER_MISSION_MODE, Packets::Scripts::PlayerMissionMode* pMode, CNetworkPlayer* pNetworkPlayer)
{
    if (pNetworkPlayer == nullptr)
        return;

    // everybody learns how this player plays the missions (the client sends it again when somebody joins)
    pMode->playerId = pNetworkPlayer->m_playerId;
    GetPacketFactory().SendToAll(*pMode, pNetworkPlayer);
}
