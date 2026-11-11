#include "stdafx.h"
#include "CCoopMission.h"
#include "network/packet_handler.h"
#include "network/packets/mission_wait_notice.h"

// The script authority's "waiting for ..." notice: to every other player that gets the authority's mission packets
PACKET_HANDLER(ePacketType::MISSION_WAIT_NOTICE, Packets::Scripts::MissionWaitNotice* packet, CNetworkPlayer* sender)
{
    if (packet->kind >= Packets::Scripts::MissionWaitNotice::KIND_COUNT || sender->m_bIndividualMode ||
        !CCoopMission::IsScriptAuthority(sender) || !CCoopMission::CanReceiveMissionPacket(sender))
        return;
    packet->senderPlayerid = sender->m_playerId;
    for (auto player : CNetworkPlayerManager::m_pPlayers)
        if (player != sender && !player->m_bIndividualMode && CCoopMission::CanReceiveMissionPacket(player))
            GetPacketFactory().Send(*packet, player);
}
