#include "stdafx.h"
#include "CJackSync.h"

#include <algorithm>
#include <CCarEnterExit.h>
#include <CDamageManager.h>
#include <CTaskComplexEnterCar.h>
#include <CTaskSimpleCarSetPedOut.h>
#include <CTaskSimpleRunAnim.h>
#include <eAnimations.h>
#include <unordered_map>

namespace
{
// how long the in-car jacked animation plays before the local victim is actually placed outside
constexpr uint32_t LOCAL_JACK_ANIM_MS = 900;

struct SLocalJack
{
    bool pending = false;
    uint32_t leaveAt = 0;
    vehicleid_t vehicleid{};
    int seatid = -1;
    int door = 0;
};

struct SPedJack
{
    uint32_t leaveAt = 0;
    vehicleid_t vehicleid{};
};

SLocalJack ms_localJack;
std::unordered_map<playerid_t, uint32_t> ms_warpSuppressedUntil;
std::unordered_map<pedid_t, uint32_t> ms_pedWarpSuppressedUntil;
std::unordered_map<pedid_t, SPedJack> ms_pendingPedJacks;

// last seat the local player was in (the dragged out task can start after the game cleared the vehicle pointer)
vehicleid_t ms_lastVehicleId{};
uint32_t ms_lastVehicleAt = 0;
int ms_lastSeatId = -1;
int ms_lastDoor = 0;

bool ms_bSentBeingJacked = false;
CTask* ms_lastPassengerJackTask = nullptr;

bool IsBeingDraggedOutTask(int taskType)
{
    switch (taskType)
    {
    case TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT:
    case TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT_AND_STAND_UP:
    case TASK_COMPLEX_CAR_QUICK_BE_DRAGGED_OUT:
    case TASK_SIMPLE_CAR_QUICK_BE_DRAGGED_OUT:
    case TASK_SIMPLE_CAR_SET_PED_QUICK_DRAGGED_OUT:
    case TASK_SIMPLE_CAR_SLOW_BE_DRAGGED_OUT:
    case TASK_SIMPLE_CAR_SET_PED_SLOW_DRAGGED_OUT:
    case TASK_SIMPLE_BIKE_JACKED:
        return true;
    default:
        return false;
    }
}

// accepts both the enter car target door (0, 8, 9, 11) and an eDoors value
int SanitizeDoor(int door)
{
    switch (door)
    {
    case 8:   // TARGET_DOOR_FRONT_RIGHT
    case 9:   // TARGET_DOOR_REAR_RIGHT
    case 11:  // TARGET_DOOR_REAR_LEFT
        return door;
    case DOOR_FRONT_RIGHT:
        return 8;
    case DOOR_REAR_LEFT:
        return 11;
    case DOOR_REAR_RIGHT:
        return 9;
    default:
        return 0;  // TARGET_DOOR_FRONT_LEFT
    }
}

bool IsLeftDoor(int seatid, int door)
{
    // the driver is always pulled out through the left door
    if (seatid < 0)
        return door == TARGET_DOOR_FRONT_LEFT || door == TARGET_DOOR_REAR_LEFT;

    return door == TARGET_DOOR_FRONT_LEFT || door == TARGET_DOOR_REAR_LEFT;
}
void PlayJackedTask(CPed* ped, CVehicle* vehicle, int seatid, int door)
{
    if (ped == nullptr || !ped->IsVTableValid() || ped->m_pIntelligence == nullptr)
        return;

    if (seatid >= 0 && vehicle != nullptr && vehicle->IsVTableValid())
        door = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(vehicle, seatid);

    door = SanitizeDoor(door);

    int animId = IsLeftDoor(seatid, door) ? ANIM_STDCARAMIMS_CAR_JACKEDLHS : ANIM_STDCARAMIMS_CAR_JACKEDRHS;
    ped->m_pIntelligence->m_TaskMgr.SetTask(
        new CTaskSimpleRunAnim(ANIM_GROUP_STDCARAMIMS, animId, 8.0f, false), TASK_PRIMARY_PRIMARY, false);
}
}  // namespace

void CJackSync::SuppressWarp(playerid_t playerid, uint32_t durationMs)
{
    if (!playerid.valid())
        return;

    ms_warpSuppressedUntil[playerid] = GetTickCount() + durationMs;
}

bool CJackSync::IsWarpSuppressed(playerid_t playerid)
{
    auto it = ms_warpSuppressedUntil.find(playerid);
    if (it == ms_warpSuppressedUntil.end())
        return false;

    if (static_cast<int32_t>(GetTickCount() - it->second) >= 0)
    {
        ms_warpSuppressedUntil.erase(it);
        return false;
    }

    return true;
}

void CJackSync::SuppressPedWarp(pedid_t pedid, uint32_t durationMs)
{
    if (!pedid.valid())
        return;

    ms_pedWarpSuppressedUntil[pedid] = GetTickCount() + durationMs;
}

bool CJackSync::IsPedWarpSuppressed(pedid_t pedid)
{
    auto it = ms_pedWarpSuppressedUntil.find(pedid);
    if (it == ms_pedWarpSuppressedUntil.end())
        return false;

    if (static_cast<int32_t>(GetTickCount() - it->second) >= 0)
    {
        ms_pedWarpSuppressedUntil.erase(it);
        return false;
    }

    return true;
}

void CJackSync::NotifyRemoteJacked(CNetworkPlayer* victim, vehicleid_t vehicleid, int seatid, int door)
{
    if (!CNetwork::m_bAuthenticated || victim == nullptr || !vehicleid.valid())
        return;

    // stop the victim's own sync from putting the copy back in the seat during the drag
    SuppressWarp(victim->m_playerId);

    Packets::Vehicles::PlayerJacked packet{};
    packet.victimPlayerId = victim->m_playerId;
    packet.vehicleid = vehicleid;
    packet.seatid = static_cast<int8_t>(std::clamp(seatid, -1, 7));
    packet.door = static_cast<int8_t>(SanitizeDoor(door));
    GetPacketFactory().Send(packet);
}

void CJackSync::NotifyPedJacked(CNetworkPed* ped, vehicleid_t vehicleid, int door)
{
    if (!CNetwork::m_bAuthenticated || ped == nullptr || !ped->m_pedId.valid() || !vehicleid.valid())
        return;

    // the copy locally dragged out must not be warped back while its syncer reacts
    SuppressPedWarp(ped->m_pedId);

    Packets::Peds::PedJacked packet{};
    packet.pedid = ped->m_pedId;
    packet.vehicleid = vehicleid;
    packet.door = static_cast<int8_t>(SanitizeDoor(door));
    GetPacketFactory().Send(packet);
}

void CJackSync::ApplyPedJacked(pedid_t pedid, vehicleid_t vehicleid, int door)
{
    CNetworkPed* networkPed = CNetworkPedManager::GetPed(pedid);
    if (networkPed == nullptr || networkPed->m_pPed == nullptr)
        return;

    CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(vehicleid);
    CVehicle* vehicle = networkVehicle != nullptr ? networkVehicle->m_pVehicle : nullptr;

    CPed* ped = networkPed->m_pPed;
    if (vehicle == nullptr || !vehicle->IsVTableValid() || !ped->m_nPedFlags.bInVehicle || ped->m_pVehicle != vehicle)
        return;

    // repeated packets must not restart the animation or postpone the exit
    auto it = ms_pendingPedJacks.find(pedid);
    if (it != ms_pendingPedJacks.end())
        return;

    PlayJackedTask(ped, vehicle, -1, door);

    // only its syncer simulates it: the copy leaves when the PED_ONFOOT of the exit arrives
    if (networkPed->m_bSyncing)
    {
        SPedJack pending{};
        pending.leaveAt = GetTickCount() + LOCAL_JACK_ANIM_MS;
        pending.vehicleid = vehicleid;
        ms_pendingPedJacks[pedid] = pending;
    }
}

void CJackSync::ApplyLocalJacked(vehicleid_t vehicleid, int seatid, int door)
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(vehicleid);

    if (localPlayer == nullptr || networkVehicle == nullptr || networkVehicle->m_pVehicle == nullptr)
        return;

    CVehicle* vehicle = networkVehicle->m_pVehicle;
    if (!localPlayer->m_nPedFlags.bInVehicle || localPlayer->m_pVehicle != vehicle)
        return;

    // a repeated packet must not restart the animation or postpone the exit
    if (ms_localJack.pending)
        return;

    if (door < 0 || door > 11)
        door = CCarEnterExit::ComputeTargetDoorToExit(vehicle, localPlayer);

    door = SanitizeDoor(door);

    PlayJackedTask(localPlayer, vehicle, seatid, door);

    ms_localJack.pending = true;
    ms_localJack.leaveAt = GetTickCount() + LOCAL_JACK_ANIM_MS;
    ms_localJack.vehicleid = vehicleid;
    ms_localJack.seatid = seatid;
    ms_localJack.door = door;
}

void CJackSync::PlayRemoteJacked(CPlayerPed* ped, CVehicle* vehicle, int seatid, int door)
{
    if (ped == nullptr || vehicle == nullptr)
        return;

    // do not move it: only the animation, its own sync keeps sending the position
    if (!ped->m_nPedFlags.bInVehicle || ped->m_pVehicle != vehicle)
        return;

    PlayJackedTask(ped, vehicle, seatid, door);
}

void CJackSync::Process()
{
    const uint32_t now = GetTickCount();

    for (auto it = ms_warpSuppressedUntil.begin(); it != ms_warpSuppressedUntil.end();)
    {
        if (static_cast<int32_t>(now - it->second) >= 0)
            it = ms_warpSuppressedUntil.erase(it);
        else
            ++it;
    }

    for (auto it = ms_pedWarpSuppressedUntil.begin(); it != ms_pedWarpSuppressedUntil.end();)
    {
        if (static_cast<int32_t>(now - it->second) >= 0)
            it = ms_pedWarpSuppressedUntil.erase(it);
        else
            ++it;
    }

    // the animation of an NPC being pulled out is over: its syncer takes it out (its PED_ONFOOT follows)
    for (auto it = ms_pendingPedJacks.begin(); it != ms_pendingPedJacks.end();)
    {
        if (static_cast<int32_t>(now - it->second.leaveAt) < 0)
        {
            ++it;
            continue;
        }

        CNetworkPed* networkPed = CNetworkPedManager::GetPed(it->first);
        CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(it->second.vehicleid);

        if (networkPed != nullptr && networkPed->m_pPed != nullptr && networkVehicle != nullptr &&
            networkVehicle->m_pVehicle != nullptr && networkPed->m_pPed->m_nPedFlags.bInVehicle &&
            networkPed->m_pPed->m_pVehicle == networkVehicle->m_pVehicle)
        {
            networkPed->RemoveFromVehicle(networkVehicle->m_pVehicle);
        }

        it = ms_pendingPedJacks.erase(it);
    }

    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (localPlayer == nullptr || !localPlayer->IsVTableValid() || localPlayer->m_pIntelligence == nullptr)
        return;

    CTaskManager& taskManager = localPlayer->m_pIntelligence->m_TaskMgr;

    // remember the seat: the dragged out task can start after the game already cleared the vehicle pointer
    if (localPlayer->m_nPedFlags.bInVehicle && localPlayer->m_pVehicle != nullptr)
    {
        if (CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(localPlayer->m_pVehicle))
        {
            ms_lastVehicleId = networkVehicle->m_vehicleId;
            ms_lastVehicleAt = now;
            ms_lastSeatId = -1;

            for (int i = 0; i < 8; i++)
            {
                if (localPlayer->m_pVehicle->m_apPassengers[i] == localPlayer)
                {
                    ms_lastSeatId = i;
                    break;
                }
            }

            ms_lastDoor =
                SanitizeDoor(CCarEnterExit::ComputeTargetDoorToExit(localPlayer->m_pVehicle, localPlayer));
        }
    }

    CTask* primaryTask = taskManager.m_aPrimaryTasks[TASK_PRIMARY_PRIMARY];
    int taskType = primaryTask != nullptr ? primaryTask->GetTaskType() : -1;
    bool beingJacked = IsBeingDraggedOutTask(taskType);

    if (!beingJacked && primaryTask != nullptr)
    {
        // the dragged out state may be a child of a complex task
        static const int draggedOutTasks[] = {TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT,
            TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT_AND_STAND_UP, TASK_COMPLEX_CAR_QUICK_BE_DRAGGED_OUT,
            TASK_SIMPLE_CAR_QUICK_BE_DRAGGED_OUT, TASK_SIMPLE_CAR_SET_PED_QUICK_DRAGGED_OUT,
            TASK_SIMPLE_CAR_SLOW_BE_DRAGGED_OUT, TASK_SIMPLE_CAR_SET_PED_SLOW_DRAGGED_OUT, TASK_SIMPLE_BIKE_JACKED};

        for (int draggedOutTask : draggedOutTasks)
        {
            if (taskManager.FindActiveTaskByType(draggedOutTask) != nullptr)
            {
                beingJacked = true;
                break;
            }
        }
    }

    // the local player is being pulled out by any ped (an NPC, or another player's ped on its own screen)
    if (beingJacked && !ms_bSentBeingJacked && ms_lastVehicleId.valid() &&
        static_cast<uint32_t>(now - ms_lastVehicleAt) < 2000)
    {
        Packets::Vehicles::PlayerBeingJacked packet{};
        packet.vehicleid = ms_lastVehicleId;
        packet.seatid = static_cast<int8_t>(ms_lastSeatId);
        packet.door = static_cast<int8_t>(ms_lastDoor);
        GetPacketFactory().Send(packet);

        ms_bSentBeingJacked = true;
    }
    else if (!beingJacked)
    {
        ms_bSentBeingJacked = false;
    }

    // entering as a passenger: the enter car hook only sees the driver task, this covers the passenger seat
    CTask* jackTask = primaryTask != nullptr && primaryTask->GetTaskType() == TASK_COMPLEX_ENTER_CAR_AS_PASSENGER
                          ? primaryTask
                          : nullptr;

    if (jackTask != ms_lastPassengerJackTask)
    {
        ms_lastPassengerJackTask = jackTask;

        if (jackTask != nullptr)
        {
            CTaskComplexEnterCar* enterTask = reinterpret_cast<CTaskComplexEnterCar*>(jackTask);
            CVehicle* vehicle = enterTask->m_pTargetVehicle;

            if (vehicle != nullptr && vehicle->IsVTableValid())
            {
                int seatid = CCarEnterExit::ComputePassengerIndexFromCarDoor(vehicle, enterTask->m_nTargetDoor);

                if (seatid >= 0 && seatid < 8)
                {
                    CPed* occupant = vehicle->m_apPassengers[seatid];
                    CNetworkPlayer* victim = CNetworkPlayerManager::GetPlayer(occupant);
                    CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(vehicle);

                    if (victim != nullptr && networkVehicle != nullptr)
                        CJackSync::NotifyRemoteJacked(
                            victim, networkVehicle->m_vehicleId, seatid, enterTask->m_nTargetDoor);
                    else if (CNetworkPed* victimPed = CNetworkPedManager::GetPed(occupant))
                    {
                        if (networkVehicle != nullptr)
                            CJackSync::NotifyPedJacked(
                                victimPed, networkVehicle->m_vehicleId, enterTask->m_nTargetDoor);
                    }
                }
            }
        }
    }

    // the animation is over: place the local victim outside (its on foot sync then removes it everywhere)
    if (ms_localJack.pending && static_cast<int32_t>(now - ms_localJack.leaveAt) >= 0)
    {
        ms_localJack.pending = false;

        CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(ms_localJack.vehicleid);
        if (networkVehicle != nullptr && networkVehicle->m_pVehicle != nullptr &&
            localPlayer->m_nPedFlags.bInVehicle && localPlayer->m_pVehicle == networkVehicle->m_pVehicle)
        {
            CVehicle* vehicle = networkVehicle->m_pVehicle;

            localPlayer->m_nPedFlags.CantBeKnockedOffBike = 2;  // 2 - normal

            auto task = CTaskSimpleCarSetPedOut(vehicle, ms_localJack.door, false);
            task.ProcessPed(localPlayer);

            Packets::Vehicles::VehicleExit exitPacket{};
            exitPacket.bForce = true;
            GetPacketFactory().Send(exitPacket);
        }
    }
}
