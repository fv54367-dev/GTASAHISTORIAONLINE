#include "stdafx.h"
#include "CStreamingSync.h"
#include "CNetworkVehicle.h"
#include "CNetworkPed.h"
#include <COpCodeSync.h>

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

// mission peds of a coop mission are shared: every client must always see them (never suppress them)
static bool IsSyncedMissionPed(unsigned char createdBy)
{
    return createdBy == MISSION_CHAR && COpCodeSync::IsSyncedMissionRunning();
}

// a ped of ours: a game ped without network record, or one this client syncs itself
static bool IsLocalPed(CPed* ped)
{
    CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
    return !networkPed || networkPed->m_bSyncing;
}

// our own copy of a scripted interior ped (shop clerk, barman...): same model on the same spot
static bool HasLocalPedOfModelNear(int modelId, const CVector& pos)
{
    for (CPed* ped : CPools::ms_pPedPool)
    {
        if (!ped || !ped->IsVTableValid() || !ped->m_matrix || ped->IsPlayer() || ped->m_nModelIndex != modelId)
            continue;

        if (!IsLocalPed(ped))
            continue;

        if (DistanceBetweenPoints(ped->GetPosition(), pos) < CStreamingSync::INTERIOR_DUPLICATE_PED_RADIUS)
            return true;
    }

    return false;
}

// the local player is inside an interior and the remote ped is in that same interior
static bool IsInLocalInterior(const CPlayerPed* localPlayer, const CVector& pos, unsigned char areaCode,
    unsigned char recordArea)
{
    if (!localPlayer || localPlayer->m_nAreaCode == 0)
        return false;

    // the remote ped has a loaded area: it must be our interior
    if (areaCode != 0)
        return areaCode == localPlayer->m_nAreaCode;

    // the remote copy was created while we were outside (no area): accept it close enough and only when the record
    // already places it in our interior
    return DistanceBetweenPoints(localPlayer->GetPosition(), pos) < CStreamingSync::INTERIOR_SAME_AREA_RADIUS &&
           recordArea == localPlayer->m_nAreaCode;
}

// keep the area of the record updated: the game doesn't tag a ped we created while we were outside the interior
static void LearnRemotePedArea(CNetworkPed* networkPed, CPed* ped, const CPlayerPed* localPlayer)
{
    if (ped->m_nAreaCode != 0)
    {
        networkPed->m_nAreaCode = ped->m_nAreaCode;
        return;
    }

    if (localPlayer->m_nAreaCode != 0 &&
        DistanceBetweenPoints(localPlayer->GetPosition(), ped->GetPosition()) < CStreamingSync::INTERIOR_SAME_AREA_RADIUS)
        networkPed->m_nAreaCode = localPlayer->m_nAreaCode;
}

// every player sees the population of his own interior: a remote ped inside our interior is a duplicate
static bool IsInteriorDuplicate(CPed* ped, CNetworkPed* networkPed)
{
    if (!ped || !ped->IsVTableValid() || ped->IsPlayer() || ped->m_nPedFlags.bInVehicle)
        return false;

    if (IsSyncedMissionPed(networkPed->m_nCreatedBy))
        return false;

    if (!IsInLocalInterior(FindPlayerPed(0), ped->GetPosition(), ped->m_nAreaCode, networkPed->m_nAreaCode))
        return false;

    // ambient peds: hide the remote copy, we already generate our own population
    if (IsAmbientPed(networkPed->m_nCreatedBy))
        return true;

    // scripted peds (shop clerk...): only hide it if our own copy of the same ped is already there
    return HasLocalPedOfModelNear(ped->m_nModelIndex, ped->GetPosition());
}

// same check for a record whose game ped is not created (streamed out or just spawned suppressed)
static bool IsInteriorDuplicateRecord(CNetworkPed* networkPed)
{
    if (IsSyncedMissionPed(networkPed->m_nCreatedBy))
        return false;

    if (!IsInLocalInterior(FindPlayerPed(0), networkPed->m_vecLastPos, 0, networkPed->m_nAreaCode))
        return false;

    if (IsAmbientPed(networkPed->m_nCreatedBy))
        return true;

    return HasLocalPedOfModelNear(networkPed->m_nModelId, networkPed->m_vecLastPos);
}

unsigned char CStreamingSync::GetLocalInteriorArea()
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    return localPlayer ? localPlayer->m_nAreaCode : 0;
}

bool CStreamingSync::ShouldSuppressPedSpawn(unsigned char createdBy, const CVector& pos, int modelId,
    unsigned char creatorArea)
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer || localPlayer->m_nAreaCode == 0)
        return false;

    // coop mission peds are shared by every client
    if (IsSyncedMissionPed(createdBy))
        return false;

    // PED_SPAWN carries no area: trust the sender's area, or fall back to distance (interiors are far from the map)
    bool sameInterior = creatorArea != 0
        ? creatorArea == localPlayer->m_nAreaCode
        : DistanceBetweenPoints(localPlayer->GetPosition(), pos) < INTERIOR_SAME_AREA_RADIUS;

    if (!sameInterior)
        return false;

    if (IsAmbientPed(createdBy))
        return true;

    return HasLocalPedOfModelNear(modelId, pos);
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
        // our own peds are never suppressed
        if (networkPed->m_bSyncing)
        {
            networkPed->m_bSuppressedDuplicate = false;
            continue;
        }

        CPed* ped = networkPed->m_pPed;

        // never suppress network player peds
        if (ped && ped->IsVTableValid() && ped->IsPlayer())
            continue;

        if (ped && ped->IsVTableValid() && ped->m_matrix)
        {
            if (!ped->m_nPedFlags.bInVehicle)
                LearnRemotePedArea(networkPed, ped, localPlayer);

            if (IsInteriorDuplicate(ped, networkPed))
            {
                networkPed->SuppressDuplicate();
                continue;
            }
        }
        else if (IsInteriorDuplicateRecord(networkPed))
        {
            networkPed->SuppressDuplicate();
            continue;
        }

        // the condition went away (we left the interior): normal streaming decides again
        networkPed->m_bSuppressedDuplicate = false;

        if (networkPed->m_bStreamedOut)
        {
            // a ped that became a mission ped (or ours) must exist; dead peds are not created again
            bool mustExist = networkPed->m_bSyncing || !IsAmbientPed(networkPed->m_nCreatedBy);
            if (mustExist ||
                (networkPed->m_fHealth > 0.0f && DistanceToLocalPlayer(networkPed->m_vecLastPos) < PED_STREAM_IN))
                networkPed->StreamIn();
            continue;
        }

        if (!IsAmbientPed(networkPed->m_nCreatedBy))
            continue;

        ped = networkPed->m_pPed;
        if (!ped || !ped->IsVTableValid() || !ped->m_matrix)
            continue;

        // peds in vehicles go away together with their vehicle
        if (ped->m_nPedFlags.bInVehicle)
            continue;

        if (DistanceToLocalPlayer(ped->GetPosition()) > PED_STREAM_OUT)
            networkPed->StreamOut();
    }
}
