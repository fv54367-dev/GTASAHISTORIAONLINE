#include "stdafx.h"
#include "CStreamingSync.h"
#include "CNetworkVehicle.h"
#include "CNetworkPed.h"

static bool IsAircraftModel(int modelId)
{
    if (modelId < 400 || modelId > 611 || !CModelInfo::ms_modelInfoPtrs[modelId])
        return false;

    auto type = ((CVehicleModelInfo*)CModelInfo::ms_modelInfoPtrs[modelId])->m_nVehicleType;
    return type == VEHICLE_PLANE || type == VEHICLE_HELI;
}

static bool IsAmbientVehicle(unsigned char createdBy)
{
    return createdBy == RANDOM_VEHICLE || createdBy == PARKED_VEHICLE;
}

static bool IsAmbientPed(unsigned char createdBy)
{
    return createdBy != MISSION_CHAR;
}

// creating a vehicle on top of another one makes them explode
static bool IsSpotTakenByVehicle(const CVector& pos)
{
    for (auto vehicle : CPools::ms_pVehiclePool)
    {
        if (vehicle && DistanceBetweenPoints(vehicle->GetPosition(), pos) < 4.0f)
            return true;
    }
    return false;
}

static float DistanceToLocalPlayer(const CVector& pos)
{
    return DistanceBetweenPoints(FindPlayerCoors(0), pos);
}

bool CStreamingSync::IsOtherPlayerGeneratingNearby()
{
    if (!CNetwork::m_bAuthenticated)
        return false;

    CVector localPos = FindPlayerCoors(0);

    for (CNetworkPlayer* networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (!networkPlayer->m_pPed || networkPlayer->m_playerId.value() > CNetworkPlayerManager::m_localPlayerId.value())
            continue;

        if (DistanceBetweenPoints(localPos, networkPlayer->m_pPed->GetPosition()) < SHARED_GENERATION_RADIUS)
            return true;
    }

    return false;
}

bool CStreamingSync::ShouldCreateVehicleAt(int modelId, unsigned char createdBy, const CVector& pos)
{
    if (!IsAmbientVehicle(createdBy))
        return true;

    return DistanceToLocalPlayer(pos) < (IsAircraftModel(modelId) ? AIRCRAFT_STREAM_IN : VEHICLE_STREAM_IN);
}

bool CStreamingSync::ShouldCreatePedAt(unsigned char createdBy, const CVector& pos)
{
    if (!IsAmbientPed(createdBy))
        return true;

    return DistanceToLocalPlayer(pos) < PED_STREAM_IN;
}

// a vehicle can go away only together with its occupants, and only if all of them are remote network peds
static bool CanStreamOutOccupants(CVehicle* vehicle)
{
    CPed* occupants[9] = {vehicle->m_pDriver};
    for (int i = 0; i < 8; i++)
        occupants[i + 1] = vehicle->m_apPassengers[i];

    for (CPed* ped : occupants)
    {
        if (!ped)
            continue;

        if (ped->IsPlayer())
            return false;

        CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
        if (!networkPed || networkPed->m_bSyncing)
            return false;
    }

    return true;
}

static void StreamOutOccupants(CVehicle* vehicle)
{
    CPed* occupants[9] = {vehicle->m_pDriver};
    for (int i = 0; i < 8; i++)
        occupants[i + 1] = vehicle->m_apPassengers[i];

    for (CPed* ped : occupants)
    {
        if (!ped)
            continue;

        if (CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped))
        {
            networkPed->StreamOut();
            // keep the record next to the vehicle, its next driver/passenger update puts it back inside
            networkPed->m_vecLastPos = vehicle->GetPosition();
        }
    }
}

void CStreamingSync::Process()
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer)
        return;

    for (CNetworkVehicle* networkVehicle : CNetworkVehicleManager::m_pVehicles)
    {
        bool aircraft = IsAircraftModel(networkVehicle->m_nModelId);
        float streamIn = aircraft ? AIRCRAFT_STREAM_IN : VEHICLE_STREAM_IN;
        float streamOut = aircraft ? AIRCRAFT_STREAM_OUT : VEHICLE_STREAM_OUT;

        if (networkVehicle->m_bStreamedOut)
        {
            // a vehicle that became a mission vehicle (or ours) must exist; wrecks are not created again
            bool mustExist = networkVehicle->m_bSyncing || !IsAmbientVehicle(networkVehicle->m_nCreatedBy);
            if (mustExist || (networkVehicle->m_fLastHealth > 0.0f &&
                                 DistanceToLocalPlayer(networkVehicle->m_vecLastPos) < streamIn &&
                                 !IsSpotTakenByVehicle(networkVehicle->m_vecLastPos)))
                networkVehicle->StreamIn();
            continue;
        }

        if (networkVehicle->m_bSyncing || !IsAmbientVehicle(networkVehicle->m_nCreatedBy))
            continue;

        CVehicle* vehicle = networkVehicle->m_pVehicle;
        if (!vehicle || !vehicle->IsVTableValid() || !vehicle->m_matrix)
            continue;

        if (vehicle == localPlayer->m_pVehicle)
            continue;

        if (DistanceToLocalPlayer(vehicle->m_matrix->pos) > streamOut && CanStreamOutOccupants(vehicle))
        {
            StreamOutOccupants(vehicle);
            networkVehicle->StreamOut();
        }
    }

    for (CNetworkPed* networkPed : CNetworkPedManager::m_pPeds)
    {
        if (networkPed->m_bStreamedOut)
        {
            // a ped that became a mission ped (or ours) must exist; dead peds are not created again
            bool mustExist = networkPed->m_bSyncing || !IsAmbientPed(networkPed->m_nCreatedBy);
            if (mustExist ||
                (networkPed->m_fHealth > 0.0f && DistanceToLocalPlayer(networkPed->m_vecLastPos) < PED_STREAM_IN))
                networkPed->StreamIn();
            continue;
        }

        if (networkPed->m_bSyncing || !IsAmbientPed(networkPed->m_nCreatedBy))
            continue;

        CPed* ped = networkPed->m_pPed;
        if (!ped || !ped->IsVTableValid() || !ped->m_matrix)
            continue;

        // peds in vehicles go away together with their vehicle
        if (ped->m_nPedFlags.bInVehicle)
            continue;

        if (DistanceToLocalPlayer(ped->GetPosition()) > PED_STREAM_OUT)
            networkPed->StreamOut();
    }
}
