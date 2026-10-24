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
#include <vector>

namespace
{
// how long the in-car jacked animation plays before the local victim is actually placed outside
constexpr uint32_t LOCAL_JACK_ANIM_MS = 900;

// C2: if the dragged out ped is still inside this long after the animation, fall back to the old raw warp
constexpr uint32_t JACK_WARP_FALLBACK_MS = 2000;

// C3: the STDCARAMIMS block is requested as streaming model 25575 + block index (same as CParachuteSync)
constexpr int ANIM_BLOCK_MODEL_BASE = 25575;

// C3: how long we keep a reference on that block so it is not freed while the animation plays
constexpr uint32_t JACKED_ANIM_BLOCK_REF_MS = 5000;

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
    playerid_t thiefPlayerId{};
    bool bDragging = false;  // the animation exit was already requested (C2)
};

SLocalJack ms_localJack;
std::unordered_map<playerid_t, uint32_t> ms_warpSuppressedUntil;
std::unordered_map<pedid_t, uint32_t> ms_pedWarpSuppressedUntil;
std::unordered_map<pedid_t, SPedJack> ms_pendingPedJacks;

// C3: the STDCARAMIMS block must be loaded and referenced while a jacked animation plays; each play schedules a
// release so the block can be freed again when the animation is long over
int ms_nJackedAnimBlock = -1;
std::vector<uint32_t> ms_jackedAnimBlockReleaseAt;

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
// C3: the jacked animation belongs to STDCARAMIMS; a client that never entered a car may not have that block loaded
// yet, and then BlendAnimation shows nothing. Load it (don't fail the caller if it can't) and reference it.
bool EnsureJackedAnimBlock()
{
    if (ms_nJackedAnimBlock < 0)
        ms_nJackedAnimBlock = CAnimManager::GetAnimationBlockIndex("STDCARAMIMS");

    if (ms_nJackedAnimBlock < 0)
        return false;

    if (ms_nJackedAnimBlock != 0 && !CAnimManager::ms_aAnimBlocks[ms_nJackedAnimBlock].bLoaded)
    {
        CStreaming::RequestModel(ANIM_BLOCK_MODEL_BASE + ms_nJackedAnimBlock, eStreamingFlags::GAME_REQUIRED);
        CStreaming::LoadAllRequestedModels(false);

        if (!CAnimManager::ms_aAnimBlocks[ms_nJackedAnimBlock].bLoaded)
            return false;
    }

    return true;
}

void PlayJackedTask(CPed* ped, CVehicle* vehicle, int seatid, int door)
{
    if (ped == nullptr || !ped->IsVTableValid() || ped->m_pIntelligence == nullptr)
        return;

    if (seatid >= 0 && vehicle != nullptr && vehicle->IsVTableValid())
        door = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(vehicle, seatid);

    door = SanitizeDoor(door);

    // C3: hold the block while the animation plays; the block is freed again from Process once it is over
    if (EnsureJackedAnimBlock() && ms_nJackedAnimBlock > 0)
    {
        CAnimManager::AddAnimBlockRef(ms_nJackedAnimBlock);
        ms_jackedAnimBlockReleaseAt.push_back(GetTickCount() + JACKED_ANIM_BLOCK_REF_MS);
    }

    int animId = IsLeftDoor(seatid, door) ? ANIM_STDCARAMIMS_CAR_JACKEDLHS : ANIM_STDCARAMIMS_CAR_JACKEDRHS;
    ped->m_pIntelligence->m_TaskMgr.SetTask(
        new CTaskSimpleRunAnim(ANIM_GROUP_STDCARAMIMS, animId, 8.0f, false), TASK_PRIMARY_PRIMARY, false);
}

// C4: once the ped is out of the car, give it back its normal AI and an explicit reaction towards its thief
void ApplyJackReaction(CNetworkPed* networkPed, playerid_t thiefPlayerId, CVehicle* vehicle)
{
    if (networkPed == nullptr)
        return;

    CPed* ped = networkPed->m_pPed;
    if (ped == nullptr || !ped->IsVTableValid() || ped->m_pIntelligence == nullptr)
        return;

    // CreateGamePed neutralizes the AI of every network ped; it is out of the car now and must react
    ped->SetPedDefaultDecisionMaker();
    ped->m_pIntelligence->SetSeeingRange(30.0);
    ped->m_pIntelligence->SetHearingRange(30.0);

    // flee the player that pulled it out; if it is not around anymore, flee the car it was pulled from
    CNetworkPlayer* thief = CNetworkPlayerManager::GetPlayer(thiefPlayerId);
    CPed* thiefPed = thief != nullptr ? thief->m_pPed : nullptr;

    if (thiefPed != nullptr && thiefPed->IsVTableValid())
    {
        plugin::Command<Commands::TASK_SMART_FLEE_CHAR>(
            CPools::GetPedRef(ped), CPools::GetPedRef(thiefPed), 30.0f, 5000);
    }
    else if (vehicle != nullptr && vehicle->IsVTableValid())
    {
        CVector pos = vehicle->GetPosition();
        plugin::Command<Commands::TASK_SMART_FLEE_POINT>(
            CPools::GetPedRef(ped), pos.x, pos.y, pos.z, 30.0f, 5000);
    }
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

bool CJackSync::IsPedJackInProgress(pedid_t pedid)
{
    // its syncer already scheduled the exit, or we are still inside the animation window
    if (ms_pendingPedJacks.find(pedid) != ms_pendingPedJacks.end())
        return true;

    return IsPedWarpSuppressed(pedid);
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

void CJackSync::NotifyPedJacked(CNetworkPed* ped, vehicleid_t vehicleid, int seatid, int door)
{
    if (!CNetwork::m_bAuthenticated || ped == nullptr || !ped->m_pedId.valid() || !vehicleid.valid())
        return;

    // the copy locally dragged out must not be warped back while its syncer reacts
    SuppressPedWarp(ped->m_pedId);

    Packets::Peds::PedJacked packet{};
    packet.pedid = ped->m_pedId;
    packet.vehicleid = vehicleid;
    packet.seatid = static_cast<int8_t>(std::clamp(seatid, -1, 7));
    packet.door = static_cast<int8_t>(SanitizeDoor(door));
    // the syncer gives the ped an explicit reaction (flee) towards the player that pulled it out
    packet.thiefPlayerId = CNetworkPlayerManager::m_localPlayerId;
    GetPacketFactory().Send(packet);
}

void CJackSync::ApplyPedJacked(pedid_t pedid, vehicleid_t vehicleid, int seatid, int door, playerid_t thiefPlayerId)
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

    PlayJackedTask(ped, vehicle, seatid, door);

    // only its syncer simulates it: the copy leaves when the PED_ONFOOT of the exit arrives
    if (networkPed->m_bSyncing)
    {
        SPedJack pending{};
        pending.leaveAt = GetTickCount() + LOCAL_JACK_ANIM_MS;
        pending.vehicleid = vehicleid;
        pending.thiefPlayerId = thiefPlayerId;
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

    // C3: the jacked animation is over: let the streaming free the STDCARAMIMS block again
    for (auto it = ms_jackedAnimBlockReleaseAt.begin(); it != ms_jackedAnimBlockReleaseAt.end();)
    {
        if (static_cast<int32_t>(now - *it) >= 0)
        {
            if (ms_nJackedAnimBlock > 0)
                CAnimManager::RemoveAnimBlockRef(ms_nJackedAnimBlock);
            it = ms_jackedAnimBlockReleaseAt.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // the animation of an NPC being pulled out is over: its syncer takes it out (its PED_ONFOOT follows)
    for (auto it = ms_pendingPedJacks.begin(); it != ms_pendingPedJacks.end();)
    {
        // first wait the animation window, then the dragged out exit itself (C2)
        if (!it->second.bDragging && static_cast<int32_t>(now - it->second.leaveAt) < 0)
        {
            ++it;
            continue;
        }

        CNetworkPed* networkPed = CNetworkPedManager::GetPed(it->first);
        CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(it->second.vehicleid);
        CVehicle* vehicle = networkVehicle != nullptr ? networkVehicle->m_pVehicle : nullptr;

        bool inCar = networkPed != nullptr && networkPed->m_pPed != nullptr && vehicle != nullptr &&
                     networkPed->m_pPed->m_nPedFlags.bInVehicle && networkPed->m_pPed->m_pVehicle == vehicle;

        if (!it->second.bDragging)
        {
            if (!inCar)
            {
                // it already left by itself: only give it the reaction
                ApplyJackReaction(networkPed, it->second.thiefPlayerId, vehicle);
                it = ms_pendingPedJacks.erase(it);
                continue;
            }

            // C2: take it out with the game's own animation instead of the raw warp (no FlushImmediately)
            networkPed->RemoveFromVehicle(vehicle, false);
            it->second.bDragging = true;
            it->second.leaveAt = now + JACK_WARP_FALLBACK_MS;
            ++it;
            continue;
        }

        if (inCar)
        {
            // fallback: the dragged out task got stuck, warp like before once the timeout is over
            if (static_cast<int32_t>(now - it->second.leaveAt) < 0)
            {
                ++it;
                continue;
            }

            networkPed->RemoveFromVehicle(vehicle, true);
        }

        // it is out: restore its normal AI and make it flee from its thief
        ApplyJackReaction(networkPed, it->second.thiefPlayerId, vehicle);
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
                                victimPed, networkVehicle->m_vehicleId, seatid, enterTask->m_nTargetDoor);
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
            CUtil::ReleaseStackCarTask(task);

            Packets::Vehicles::VehicleExit exitPacket{};
            exitPacket.bForce = true;
            GetPacketFactory().Send(exitPacket);
        }
    }
}
