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
    packet.sweetProgress = ms_nLocalSweetProgress;
    GetPacketFactory().Send(packet);
}

void CMissionMode::UpdateSweetProgress(int counter)
{
    if (counter == ms_nLocalSweetProgress)
        return;

    ms_nLocalSweetProgress = counter;
    SendLocal();
}

bool CMissionMode::FindSweetMismatch(int localCounter, std::string& outName, int& outTheirCounter)
{
    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer == nullptr || pNetworkPlayer->m_bIndividualMode || pNetworkPlayer->m_nSweetProgress < 0)
            continue;

        if (pNetworkPlayer->m_nSweetProgress != localCounter)
        {
            outName = pNetworkPlayer->GetName();
            outTheirCounter = pNetworkPlayer->m_nSweetProgress;
            return true;
        }
    }

    return false;
}

std::string CMissionMode::GetSweetMissionName(int counter)
{
    static const char* const aszNames[] = {"Tagging Up Turf", "Cleaning The Hood", "Drive-Thru", "Nines And AK's", "Drive-By",
        "Sweet's Girl", "Cesar Vialpando"};
    if (counter >= 0 && counter < (int)(sizeof(aszNames) / sizeof(aszNames[0])))
        return aszNames[counter];

    return "otra mision";
}

void CMissionMode::ShowProgressMismatch(const std::string& otherName, int theirCounter, int localCounter)
{
    // the marker is asked every frame while the player stands in it
    const uint32_t now = GetTickCount();
    if (now - ms_nLastMismatchTick < 5000)
        return;
    ms_nLastMismatchTick = now;

    static char szMessage[160];
    snprintf(szMessage, sizeof(szMessage), "Progreso distinto: %s va por %s y vos por %s. Uno pasa a individual (F1).", otherName.c_str(),
        GetSweetMissionName(theirCounter).c_str(), GetSweetMissionName(localCounter).c_str());
    CMessages::AddMessageJumpQ(szMessage, 5000, 0, false);
    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No pueden empezar en coop: " + otherName + " va por " + GetSweetMissionName(theirCounter) +
        " y vos por " + GetSweetMissionName(localCounter) + ". Para jugar juntos tienen que ir por la misma mision: alguno pasa a modo individual (F1).");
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

void CMissionMode::ShowNextMissions()
{
    // the counter of the compiled main.scm (see CCommandLocateAllPlayersOnFoot3D): Sweet's missions are the main story line
    const int counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]);
    std::string line = "{c7a6ff}[Coop]{d6dce8} Tu siguiente mision de Sweet: " + GetSweetMissionName(counter);
    if (counter > 6)
        line += " (contador " + std::to_string(counter) + ")";
    CChat::AddMessage(line);

    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer == nullptr)
            continue;

        std::string other = "{c7a6ff}[Coop]{d6dce8} " + pNetworkPlayer->GetName() + " (" +
                            (pNetworkPlayer->m_bIndividualMode ? "individual" : "coop") + "): ";
        other += pNetworkPlayer->m_nSweetProgress < 0 ? "todavia no avisa su progreso" : GetSweetMissionName(pNetworkPlayer->m_nSweetProgress);
        if (pNetworkPlayer->m_nSweetProgress >= 0 && pNetworkPlayer->m_nSweetProgress == counter)
            other += " (igual que vos)";
        CChat::AddMessage(other);
    }

    CChat::AddMessage(std::string("{c7a6ff}[Coop]{d6dce8} Tu modo: ") + (ms_bIndividual ? "individual" : "cooperativo") + " (F1 lo cambia).");
}
