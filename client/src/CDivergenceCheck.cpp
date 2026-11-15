#include "stdafx.h"
#include "CDivergenceCheck.h"
#include "CConfigLoader.h"
#include "CServerTime.h"
#include "network/packets/divergence.h"

namespace
{
using Packets::Divergence::DivergenceEntry;
using Packets::Divergence::DivergenceReport;

int16_t Metres(float value)
{
    return static_cast<int16_t>(std::clamp(std::lround(value), -32768L, 32767L));
}

uint8_t Byte(float value)
{
    return static_cast<uint8_t>(std::clamp(std::lround(value), 0L, 255L));
}

void FillPosition(DivergenceEntry& entry, const CVector& pos)
{
    entry.x = Metres(pos.x);
    entry.y = Metres(pos.y);
    entry.z = Metres(pos.z);
}

void FillVehicle(DivergenceEntry& entry, CNetworkVehicle* networkVehicle)
{
    entry.id = networkVehicle->m_vehicleId.packed();
    entry.kind = Packets::Divergence::KIND_VEHICLE;
    if (networkVehicle->m_bSyncing)
        entry.flags |= Packets::Divergence::FLAG_SYNCING;

    CVehicle* vehicle = networkVehicle->m_pVehicle;
    if (vehicle != nullptr && !networkVehicle->m_bStreamedOut && vehicle->m_matrix != nullptr)
    {
        entry.flags |= Packets::Divergence::FLAG_EXISTS;
        if (vehicle->m_nStatus == STATUS_WRECKED || vehicle->m_fHealth <= 0.0f)
            entry.flags |= Packets::Divergence::FLAG_DEAD;
        FillPosition(entry, vehicle->m_matrix->pos);
        entry.health = Byte(vehicle->m_fHealth / 4.0f);
        // move speed is in units per 1/50 s
        entry.speed = Byte(vehicle->m_vecMoveSpeed.Magnitude() * 50.0f);
        return;
    }
    FillPosition(entry, networkVehicle->m_vecLastPos);
    entry.health = Byte(networkVehicle->m_fLastHealth / 4.0f);
}

void FillPed(DivergenceEntry& entry, CNetworkPed* networkPed)
{
    entry.id = networkPed->m_pedId.packed();
    entry.kind = Packets::Divergence::KIND_PED;
    if (networkPed->m_bSyncing)
        entry.flags |= Packets::Divergence::FLAG_SYNCING;

    CPed* ped = networkPed->m_pPed;
    if (ped != nullptr && !networkPed->m_bStreamedOut && ped->m_matrix != nullptr)
    {
        entry.flags |= Packets::Divergence::FLAG_EXISTS;
        if (!ped->IsAlive())
            entry.flags |= Packets::Divergence::FLAG_DEAD;
        if (ped->m_nPedFlags.bInVehicle)
            entry.flags |= Packets::Divergence::FLAG_IN_VEHICLE;
        FillPosition(entry, ped->m_nPedFlags.bInVehicle && ped->m_pVehicle && ped->m_pVehicle->m_matrix
                                ? ped->m_pVehicle->m_matrix->pos
                                : ped->m_matrix->pos);
        entry.health = Byte(ped->m_fHealth);
        CPhysical* moving = ped->m_nPedFlags.bInVehicle && ped->m_pVehicle ? static_cast<CPhysical*>(ped->m_pVehicle)
                                                                           : static_cast<CPhysical*>(ped);
        entry.speed = Byte(moving->m_vecMoveSpeed.Magnitude() * 50.0f);
        return;
    }
    FillPosition(entry, networkPed->m_vecLastPos);
}
}  // namespace

void CDivergenceCheck::Process()
{
    // nothing before the first server-time answer: the slot would be the PC's uptime
    if (!CConfigLoader::ms_bDivergenceCheck || !CNetwork::m_bAuthenticated || CServerTime::m_serverTimeOffset == 0)
        return;

    const uint32_t slot = g_serverTime / Packets::Divergence::SLOT_MS;
    if (slot == ms_nLastSlot)
        return;
    ms_nLastSlot = slot;
    SendReport(slot);
}

void CDivergenceCheck::SendReport(uint32_t slot)
{
    DivergenceReport packet{};
    packet.slot = slot;
    auto flush = [&packet](bool last) {
        packet.last = last;
        GetPacketFactory().Send(packet);
        packet.part++;
        packet.count = 0;
    };

    for (CNetworkVehicle* networkVehicle : CNetworkVehicleManager::m_pVehicles)
    {
        DivergenceEntry& entry = packet.entries[packet.count++];
        entry = {};
        FillVehicle(entry, networkVehicle);
        if (packet.count == DivergenceReport::MAX_ENTRIES)
            flush(false);
    }
    for (CNetworkPed* networkPed : CNetworkPedManager::m_pPeds)
    {
        DivergenceEntry& entry = packet.entries[packet.count++];
        entry = {};
        FillPed(entry, networkPed);
        if (packet.count == DivergenceReport::MAX_ENTRIES)
            flush(false);
    }
    flush(true);
}
