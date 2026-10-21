#include "stdafx.h"
#include "CVsRace.h"
#include "CMissionMirror.h"
#include <mission_ids.h>
#include <algorithm>
#include <vector>

// CCarCtrl::CarDensityMultiplier and CCarCtrl::bAllowEmergencyServicesToBeCreated (verified in gta-reversed CarCtrl.h), the same
// the temporary patches of CPatch.cpp use. CPopulation::PedDensityMultiplier is in the sdk.
static constexpr uintptr_t ADDR_CAR_DENSITY = 0x8A5B20;
static constexpr uintptr_t ADDR_EMERGENCY_ALLOWED = 0x8A5B28;

bool CVsRace::IsActive()
{
    return ms_bActive;
}

void CVsRace::Enter()
{
    ms_bActive = true;
    ms_nLastClearTick = 0;

    // what the race found, to give it back
    ms_fPedDensity = CPopulation::PedDensityMultiplier;
    ms_fCarDensity = *reinterpret_cast<float*>(ADDR_CAR_DENSITY);
    ms_bEmergency = *reinterpret_cast<unsigned char*>(ADDR_EMERGENCY_ALLOWED);
    ms_nMaxWanted = CWanted::MaximumWantedLevel;

    CWanted::SetMaximumWantedLevel(0);
    Command<Commands::CLEAR_WANTED_LEVEL>(0);

    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Carrera VS: sin peatones, trafico ni policia mientras corran juntos.");
}

void CVsRace::Exit()
{
    ms_bActive = false;

    CPopulation::PedDensityMultiplier = ms_fPedDensity;
    *reinterpret_cast<float*>(ADDR_CAR_DENSITY) = ms_fCarDensity;
    *reinterpret_cast<unsigned char*>(ADDR_EMERGENCY_ALLOWED) = ms_bEmergency;
    CWanted::SetMaximumWantedLevel(static_cast<int>(ms_nMaxWanted));

    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Termino la carrera VS: vuelve el trafico y la gente.");
}

// the race script writes the car density itself (1.0 when it ends), so it is put back to 0 every frame
void CVsRace::Reassert()
{
    CPopulation::PedDensityMultiplier = 0.0f;
    *reinterpret_cast<float*>(ADDR_CAR_DENSITY) = 0.0f;
    *reinterpret_cast<unsigned char*>(ADDR_EMERGENCY_ALLOWED) = 0;

    // the ones around when it started (and the ones the other players' games stream in): the cars and peds of the game, not
    // the mission ones (the racers' cars and the other players are mission entities)
    const uint32_t now = GetTickCount();
    if (now - ms_nLastClearTick < 3000)
        return;
    ms_nLastClearTick = now;

    CPlayerPed* pPlayer = FindPlayerPed(0);
    if (pPlayer == nullptr)
        return;

    const CVector pos = pPlayer->GetPosition();
    Command<Commands::CLEAR_AREA_OF_CARS>(pos.x - 250.0f, pos.y - 250.0f, pos.z - 100.0f, pos.x + 250.0f, pos.y + 250.0f, pos.z + 100.0f);
    Command<Commands::CLEAR_AREA_OF_CHARS>(pos.x - 250.0f, pos.y - 250.0f, pos.z - 100.0f, pos.x + 250.0f, pos.y + 250.0f, pos.z + 100.0f);
}

// the racers' cars of the script (mission vehicles with a driver that is not a player) are the NPC opponents: every game runs its
// own and they overlap the other players' ones, so in a VS battle they are hidden and intangible. The cars the players drive stay.
// Every game places its player on the same grid slot: a player that starts on the spot of a lower id player is moved to the
// slot of one of the hidden NPC cars (the grid of the race, a valid place by construction). The slot depends on how many racers
// have a lower id, so every game gives each player a different one
void CVsRace::HideNpcRacersAndSeparate()
{
    CPlayerPed* pLocal = FindPlayerPed(0);
    if (pLocal == nullptr)
        return;

    CVehicle* pMine = pLocal->m_nPedFlags.bInVehicle ? pLocal->m_pVehicle : nullptr;
    const uint32_t myId = CNetworkPlayerManager::m_localPlayerId.value();
    bool bOverlap = false;
    std::vector<CVehicle*> npcCars;

    for (auto pVehicle : CPools::ms_pVehiclePool)
    {
        if (pVehicle == nullptr || pVehicle == pMine || pVehicle->m_matrix == nullptr)
            continue;

        CPed* pDriver = pVehicle->m_pDriver;
        CNetworkPlayer* pDriverPlayer = pDriver ? CNetworkPlayerManager::GetPlayer(pDriver) : nullptr;

        if (pDriverPlayer != nullptr)
        {
            // the cars of the players are always seen and solid
            pVehicle->m_bIsVisible = true;
            pDriver->m_bIsVisible = true;
            // the stadium is its own area (the log showed the remote car in area 0 and the local player in area 7): the game only
            // draws what is in the area of the camera, so the cars of the other players are put in ours
            pVehicle->m_nAreaCode = pLocal->m_nAreaCode;
            pDriver->m_nAreaCode = pLocal->m_nAreaCode;

            if (pMine != nullptr && pMine->m_matrix != nullptr && pDriverPlayer->m_playerId.value() < myId &&
                (pVehicle->GetPosition() - pMine->GetPosition()).Magnitude() < 2.0f)
                bOverlap = true;
            continue;
        }

        if (pVehicle->m_nCreatedBy != MISSION_VEHICLE || pDriver == nullptr || pDriver == pLocal)
            continue;

        pVehicle->m_bIsVisible = false;
        pVehicle->m_bUsesCollision = false;
        pDriver->m_bIsVisible = false;
        npcCars.push_back(pVehicle);
    }

    // evidence for "the cars of the other players are not seen": what this client has of them, every 2 s
    const uint32_t now = GetTickCount();
    if (now - ms_nLastLogTick >= 2000)
    {
        ms_nLastLogTick = now;
        for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
        {
            if (pNetworkPlayer == nullptr || pNetworkPlayer->m_pPed == nullptr)
                continue;

            CPed* pPed = pNetworkPlayer->m_pPed;
            CVehicle* pCar = pPed->m_nPedFlags.bInVehicle ? pPed->m_pVehicle : nullptr;
            if (pCar != nullptr && pCar->m_matrix != nullptr)
                CMissionMirror::LogEventf("vs-remote-car player=%d car=%d pos=%.0f,%.0f,%.0f visible=%d area=%d localArea=%d npcCars=%d dist=%.0f",
                    (int)pNetworkPlayer->m_playerId.value(), pCar->m_nModelIndex, pCar->GetPosition().x, pCar->GetPosition().y,
                    pCar->GetPosition().z, pCar->m_bIsVisible ? 1 : 0, (int)pCar->m_nAreaCode, (int)pLocal->m_nAreaCode,
                    (int)npcCars.size(), (pCar->GetPosition() - pLocal->GetPosition()).Magnitude());
            else
                CMissionMirror::LogEventf("vs-remote-car player=%d no-car ped-pos=%.0f,%.0f,%.0f area=%d localArea=%d",
                    (int)pNetworkPlayer->m_playerId.value(), pPed->GetPosition().x, pPed->GetPosition().y, pPed->GetPosition().z,
                    (int)pPed->m_nAreaCode, (int)pLocal->m_nAreaCode);
        }
    }

    if (!bOverlap || pMine == nullptr)
        return;

    // how many racers go before me (lower id)
    int nRank = 0;
    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer && IsRaceMissionId(pNetworkPlayer->m_nRunningMission) && pNetworkPlayer->m_playerId.value() < myId)
            nRank++;
    }
    if (nRank == 0)
        return;

    // the grid slots, nearest first
    const CVector start = pMine->GetPosition();
    std::sort(npcCars.begin(), npcCars.end(), [&start](CVehicle* a, CVehicle* b)
        { return (a->GetPosition() - start).Magnitude() < (b->GetPosition() - start).Magnitude(); });

    // the copies of the same slot (the NPC cars of the other games) count once
    {
        std::vector<CVehicle*> slots;
        for (CVehicle* pCar : npcCars)
        {
            bool bDup = false;
            for (CVehicle* pSlot : slots)
            {
                if ((pSlot->GetPosition() - pCar->GetPosition()).Magnitude() < 1.5f)
                {
                    bDup = true;
                    break;
                }
            }
            if (!bDup)
                slots.push_back(pCar);
        }
        npcCars.swap(slots);
    }

    if ((size_t)nRank <= npcCars.size())
    {
        CVehicle* pSlot = npcCars[nRank - 1];
        const CVector pos = pSlot->GetPosition();
        const float heading = pSlot->GetHeading();
        pMine->Teleport(pos, false);
        pMine->SetHeading(heading);
        CMissionMirror::LogEventf("vs-race-slot rank=%d npcCars=%d pos=%.0f,%.0f,%.0f", nRank, (int)npcCars.size(), pos.x, pos.y, pos.z);
    }
    else
    {
        // no free grid slot (more players than NPC cars): behind the others
        const CMatrix& m = *pMine->m_matrix;
        CVector pos = start - m.up * (7.0f * nRank) + m.right * ((nRank % 2) ? -3.0f : 3.0f);
        pos.z += 0.5f;
        pMine->Teleport(pos, false);
    }
}

void CVsRace::Process()
{
    bool bVs = false;

    if (CNetwork::m_bAuthenticated && IsRaceMissionId(CMissionMirror::GetRunningMissionId()))
    {
        for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
        {
            if (pNetworkPlayer && IsRaceMissionId(pNetworkPlayer->m_nRunningMission))
            {
                bVs = true;
                break;
            }
        }
    }

    if (bVs && !ms_bActive)
        Enter();
    else if (!bVs && ms_bActive)
        Exit();

    if (ms_bActive)
    {
        Reassert();
        HideNpcRacersAndSeparate();
    }
}

void CVsRace::Init()
{
    Events::gameProcessEvent.after += []
    {
        Process();
    };
}
