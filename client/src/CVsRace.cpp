#include "stdafx.h"
#include "CVsRace.h"
#include "CMissionMirror.h"
#include <mission_ids.h>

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
        Reassert();
}

void CVsRace::Init()
{
    Events::gameProcessEvent.after += []
    {
        Process();
    };
}
