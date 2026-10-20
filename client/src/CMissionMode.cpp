#include "stdafx.h"
#include "CMissionMode.h"
#include <network/packets/scripts.h>

bool CMissionMode::AnyOtherCoop()
{
    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer && !pNetworkPlayer->m_bIndividualMode)
            return true;
    }

    return false;
}

bool CMissionMode::IsPlayingAlone()
{
    return ms_bIndividual || !AnyOtherCoop();
}

void CMissionMode::SendLocal()
{
    if (!CNetwork::m_bAuthenticated)
        return;

    Packets::Scripts::PlayerMissionMode packet{};
    packet.individual = ms_bIndividual;
    GetPacketFactory().Send(packet);
}

void CMissionMode::SetIndividual(bool bIndividual)
{
    if (ms_bIndividual == bIndividual)
        return;

    ms_bIndividual = bIndividual;
    SendLocal();

    CChat::AddMessage(bIndividual ? "{c7a6ff}[Coop]{d6dce8} Misiones en modo INDIVIDUAL: las jugas solo, sin esperar a nadie."
                                  : "{c7a6ff}[Coop]{d6dce8} Misiones en modo COOPERATIVO: las jugas con los demas jugadores en coop.");
}
