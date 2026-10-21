#include "stdafx.h"
#include "CMissionMode.h"
#include "COpCodeSync.h"
#include "CCoopMission.h"
#include "CMissionMirror.h"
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

    ms_nLastSendTick = GetTickCount();

    Packets::Scripts::PlayerMissionMode packet{};
    packet.individual = ms_bIndividual;
    packet.sweetProgress = ms_nLocalSweetProgress;
    packet.runningMission = ms_nLocalRunningMission;
    GetPacketFactory().Send(packet);
}

void CMissionMode::Init()
{
    Events::gameProcessEvent.after += []
    {
        if (!CNetwork::m_bAuthenticated)
            return;

        // $flag_sweet_mission_counter of the compiled main.scm (see CCommandLocateAllPlayersOnFoot3D); main.scm is loaded
        // once the game runs, so the value is always valid here
        const int counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]);
        if (counter >= 0 && counter <= 255)
            ms_nLocalSweetProgress = counter;

        // the mission this game runs: the others need it at once (a VS race starts when two players run the same)
        const int missionId = CMissionMirror::GetRunningMissionId();
        const bool bMissionChanged = missionId != ms_nLocalRunningMission;
        ms_nLocalRunningMission = missionId;

        if (bMissionChanged || GetTickCount() - ms_nLastSendTick > 5000)
            SendLocal();
    };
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

void CMissionMode::ShowIndividualOnlyHint()
{
    const uint32_t now = GetTickCount();
    if (now - ms_nLastMismatchTick < 5000)
        return;
    ms_nLastMismatchTick = now;

    CMessages::AddMessageJumpQ("Esta mision es solo individual. Cambia tu modo con F1 a individual para empezarla.", 5000, 0, false);
    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Esta mision no se juega en coop. Cambia tu modo a individual (F1) para empezarla.");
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
        other += pNetworkPlayer->m_nSweetProgress < 0 ? "todavia no avisa su progreso (unos segundos)" : GetSweetMissionName(pNetworkPlayer->m_nSweetProgress);
        if (pNetworkPlayer->m_nSweetProgress >= 0 && pNetworkPlayer->m_nSweetProgress == counter)
            other += " (igual que vos)";
        CChat::AddMessage(other);
    }

    CChat::AddMessage(std::string("{c7a6ff}[Coop]{d6dce8} Tu modo: ") + (ms_bIndividual ? "individual" : "cooperativo") + " (F1 lo cambia).");
}

void CMissionMode::EqualizeWith(const std::string& playerName)
{
    if (playerName.empty())
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Uso: /igualar <nombre del jugador>. Pone tu progreso de las misiones de Sweet igual al suyo.");
        return;
    }

    // a name or the start of it, any case
    auto lower = [](std::string text)
    {
        for (auto& c : text)
            c = (char)tolower((unsigned char)c);
        return text;
    };

    CNetworkPlayer* pTarget = nullptr;
    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer && lower(pNetworkPlayer->GetName()).rfind(lower(playerName), 0) == 0)
        {
            pTarget = pNetworkPlayer;
            break;
        }
    }

    if (pTarget == nullptr)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No hay ningun jugador conectado que se llame asi.");
        return;
    }

    if (pTarget->m_nSweetProgress < 0)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} " + pTarget->GetName() + " todavia no avisa su progreso: espera unos segundos y repeti el comando.");
        return;
    }

    if (COpCodeSync::IsLocalMissionRunning() || CCoopMission::IsActive())
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} No se puede igualar durante una mision.");
        return;
    }

    int& counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]);
    if (counter == pTarget->m_nSweetProgress)
    {
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Tu progreso ya es igual al de " + pTarget->GetName() + ": " + GetSweetMissionName(counter) + ".");
        return;
    }

    // it changes what Sweet's marker starts for him and skips (or repeats) missions without what they give: ask twice
    const uint32_t now = GetTickCount();
    if (!(ms_equalizeTarget == pTarget->m_playerId) || now - ms_nEqualizeTick > 15000)
    {
        ms_equalizeTarget = pTarget->m_playerId;
        ms_nEqualizeTick = now;
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Tu proxima mision de Sweet pasaria de " + GetSweetMissionName(counter) + " a " +
                          GetSweetMissionName(pTarget->m_nSweetProgress) + " (la de " + pTarget->GetName() +
                          "). Solo cambia la cadena de Sweet; si es adelante, te saltea misiones y lo que dan. Repeti /igualar " +
                          playerName + " en 15 segundos para confirmar.");
        return;
    }

    ms_equalizeTarget = playerid_t{};
    counter = pTarget->m_nSweetProgress;
    UpdateSweetProgress(counter);
    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Listo: tu siguiente mision de Sweet es " + GetSweetMissionName(counter) + ". Guarda la partida con /guardar.");
}
