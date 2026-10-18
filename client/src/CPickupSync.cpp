#include "stdafx.h"
#include "CPickupSync.h"
#include <CPickups.h>

struct SSyncedPickup
{
    uint32_t pickupid;
    int handle;
};

static std::vector<SSyncedPickup> ms_syncedPickups;
static bool ms_bCreatingDeadPedPickups = false;
static uint32_t ms_nextPickupCounter = 0;

static constexpr size_t MAX_SYNCED_PICKUPS = 64;

// collecting a pickup only sets its type to PICKUP_NONE, the handle stays valid until the slot is reused
static bool IsPickupAlive(int handle)
{
    int index = CPickups::GetActualPickupIndex(handle);
    return index != -1 && CPickups::aPickUps[index].m_nPickupType != PICKUP_NONE;
}

static void RemoveTrackedPickup(size_t index)
{
    ms_syncedPickups.erase(ms_syncedPickups.begin() + index);
}

static void __fastcall CPed__CreateDeadPedWeaponPickups_Hook(CPed* This)
{
    if (!CNetwork::m_bAuthenticated)
    {
        This->CreateDeadPedWeaponPickups();
        return;
    }

    // a network player's own client drops his weapons
    if (This != FindPlayerPed(0) && CNetworkPlayerManager::GetPlayer(This))
        return;

    // the client that syncs this ped creates the pickups and sends them to the others
    if (auto networkPed = CNetworkPedManager::GetPed(This))
    {
        if (!networkPed->m_bSyncing)
            return;
    }

    ms_bCreatingDeadPedPickups = true;
    This->CreateDeadPedWeaponPickups();
    ms_bCreatingDeadPedPickups = false;
}

static int __cdecl CPickups__GenerateNewOne_WeaponType_Hook(
    CVector coors, eWeaponType weaponType, unsigned char pickupType, unsigned int ammo, bool isEmpty, char* message)
{
    int handle = CPickups::GenerateNewOne_WeaponType(coors, weaponType, pickupType, ammo, isEmpty, message);

    if (!ms_bCreatingDeadPedPickups || handle == -1 || !CNetwork::m_bAuthenticated)
        return handle;

    if (ms_syncedPickups.size() >= MAX_SYNCED_PICKUPS)
        ms_syncedPickups.erase(ms_syncedPickups.begin());

    Packets::World::PickupSpawn packet{};
    packet.pickupid = (CNetworkPlayerManager::m_localPlayerId.value() << 24) | (ms_nextPickupCounter++ & 0xFFFFFF);
    packet.weaponType = weaponType;
    packet.pickupType = pickupType;
    packet.ammo = ammo;
    packet.pos = coors;
    GetPacketFactory().Send(packet);

    ms_syncedPickups.push_back({packet.pickupid, handle});

    return handle;
}

void CPickupSync::InjectHooks()
{
    patch::RedirectCall(0x630755, CPed__CreateDeadPedWeaponPickups_Hook);  // inside CTaskSimpleDie/death processing
    patch::RedirectCall(0x4592F7, CPickups__GenerateNewOne_WeaponType_Hook);  // inside CPed::CreateDeadPedWeaponPickups
}

void CPickupSync::Process()
{
    for (size_t i = 0; i < ms_syncedPickups.size();)
    {
        if (!IsPickupAlive(ms_syncedPickups[i].handle))
        {
            // picked up (or timed out) here, remove it for the others
            Packets::World::PickupRemove packet{};
            packet.pickupid = ms_syncedPickups[i].pickupid;
            GetPacketFactory().Send(packet);

            RemoveTrackedPickup(i);
            continue;
        }
        i++;
    }
}

void CPickupSync::HandleSpawn(Packets::World::PickupSpawn* packet)
{
    if (packet->weaponType <= WEAPON_UNARMED || packet->weaponType > WEAPON_PARACHUTE)
        return;

    for (auto& pickup : ms_syncedPickups)
    {
        if (pickup.pickupid == packet->pickupid)
            return;
    }

    if (ms_syncedPickups.size() >= MAX_SYNCED_PICKUPS)
        ms_syncedPickups.erase(ms_syncedPickups.begin());

    int handle = CPickups::GenerateNewOne_WeaponType(
        packet->pos, (eWeaponType)packet->weaponType, packet->pickupType, packet->ammo, false, nullptr);

    if (handle != -1)
        ms_syncedPickups.push_back({packet->pickupid, handle});
}

void CPickupSync::HandleRemove(Packets::World::PickupRemove* packet)
{
    for (size_t i = 0; i < ms_syncedPickups.size(); i++)
    {
        if (ms_syncedPickups[i].pickupid != packet->pickupid)
            continue;

        if (IsPickupAlive(ms_syncedPickups[i].handle))
            CPickups::RemovePickUp(ms_syncedPickups[i].handle);

        RemoveTrackedPickup(i);
        return;
    }
}
