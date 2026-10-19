#include "CNetworkPlayerManager.h"
#include "CRTTBroadcastManager.h"
#include "CPacketFactory.h"
#include "logger.h"
#include "network/packet.h"
#include "network/packets/system.h"
#include "serialize.h"
#include "stdafx.h"
#include <network/packets/vehicles.h>
#include <network/packets/peds.h>
#include <network/packets/scripts.h>
#include "CPersistence.h"
#include "CStorySave.h"
#include "CHandover.h"
#include "CCoopMission.h"
#include "CSaveManager.h"
#include "CServerConsole.h"
#include "CStringUtil.h"
#include <chrono>
#include <list>
#include <random>

// lag simulator (server-config.ini sim-latency-ms, sim-jitter-ms, sim-loss-percent; all 0 = off, sends untouched).
// Outgoing packets wait in a queue until their time; unreliable ones can also be dropped, reliable ones only delayed.
// The order per peer is kept (the jitter bunches packets instead of reordering them).
namespace
{
struct SDelayedPacket
{
    ENetPeer* peer;
    enet_uint32 connectID;
    enet_uint8 channel;
    ENetPacket* packet;
    uint32_t due;
};

std::list<SDelayedPacket> g_delayedPackets;
std::unordered_map<ENetPeer*, uint32_t> g_lastDueByPeer;
uint32_t g_simLatencyMs = 0;
uint32_t g_simJitterMs = 0;
uint32_t g_simLossPercent = 0;
std::mt19937 g_simRandom{std::random_device{}()};

uint32_t SimNowMs()
{
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

bool IsLagSimEnabled()
{
    return g_simLatencyMs != 0 || g_simJitterMs != 0 || g_simLossPercent != 0;
}

// lag simulator on: queue (or drop) instead of enet_peer_send. The queue holds its own reference on the packet,
// so callers keep freeing it when nobody references it (referenceCount == 0)
void SimSend(ENetPeer* peer, enet_uint8 channel, ENetPacket* packet, bool reliable)
{
    if (!reliable && g_simLossPercent != 0 && g_simRandom() % 100 < g_simLossPercent)
        return;  // lost

    int delay = (int)g_simLatencyMs;
    if (g_simJitterMs != 0)
        delay += (int)(g_simRandom() % (2 * g_simJitterMs + 1)) - (int)g_simJitterMs;
    if (delay < 0)
        delay = 0;

    uint32_t due = SimNowMs() + (uint32_t)delay;
    uint32_t& lastDue = g_lastDueByPeer[peer];
    if ((int32_t)(lastDue - due) > 0)
        due = lastDue;
    lastDue = due;

    packet->referenceCount++;
    g_delayedPackets.push_back({peer, peer->connectID, channel, packet, due});
}

void SimFlush()
{
    if (g_delayedPackets.empty())
        return;

    uint32_t now = SimNowMs();
    for (auto it = g_delayedPackets.begin(); it != g_delayedPackets.end();)
    {
        if ((int32_t)(it->due - now) > 0)
        {
            ++it;
            continue;
        }

        ENetPacket* packet = it->packet;
        packet->referenceCount--;
        // the peer may have left (or the slot was reused by another connection) while the packet waited
        if (it->peer->state == ENET_PEER_STATE_CONNECTED && it->peer->connectID == it->connectID)
            enet_peer_send(it->peer, it->channel, packet);
        if (packet->referenceCount == 0)
            enet_packet_destroy(packet);
        it = g_delayedPackets.erase(it);
    }
}
}  // namespace

bool CNetwork::Init(unsigned short port)
{
    if (enet_initialize() != 0)  // try to init enet
    {
        printf("[ERROR] : ENET_INIT FAILED TO INITIALIZE\n");
        return false;
    }

    ENetAddress address;

    address.host = ENET_HOST_ANY;  // bind server ip
    address.port = port;           // bind server port

    // TODO: `ConfigManager::GetConfigMaxPlayers`
    ENetHost* pENetHost =
        enet_host_create(&address, Config::MAX_SERVER_PLAYERS, (int)ePacketChannel::COUNT, 0, 0);  // create enet host

    if (pENetHost == nullptr)
    {
        printf("[ERROR] : ENET_UDP_SERVER_SOCKET FAILED TO CREATE\n");
        return false;
    }

    printf("[!] : Server started on port %d\n", port);

    g_simLatencyMs = CConfigManager::GetConfigSimLatencyMs();
    g_simJitterMs = CConfigManager::GetConfigSimJitterMs();
    g_simLossPercent = CConfigManager::GetConfigSimLossPercent();
    if (IsLagSimEnabled())
    {
        printf("[!] : LAG SIMULATOR ON: latency %u ms, jitter +/-%u ms, loss %u%% (unreliable only)\n", g_simLatencyMs,
            g_simJitterMs, g_simLossPercent);
    }
    if (CConfigManager::GetConfigTestCommands())
    {
        printf("[!] : Test commands ON (/traer, /caminar)\n");
    }

    ENetEvent eNetEvent{};
    while (true)  // waiting for event
    {
        CServerTime::Update();
        CRTTBroadcastManager::Update();
        CServerConsole::Process();
        CSaveManager::Process();
        CCoopMission::Process();
        SimFlush();

        while (enet_host_service(pENetHost, &eNetEvent, 1) > 0)
        {
            switch (eNetEvent.type)
            {
                case ENET_EVENT_TYPE_CONNECT:
                {
                    CNetwork::HandlePeerConnected(eNetEvent);
                    break;
                }
                case ENET_EVENT_TYPE_RECEIVE:
                {
                    CNetworkPlayer* pNetworkPlayer = CNetworkPlayerManager::GetPlayer(eNetEvent.peer);
                    if (pNetworkPlayer != nullptr)
                    {
                        GetPacketFactory().Receive(
                            eNetEvent.packet->data, eNetEvent.packet->dataLength, pNetworkPlayer);
                    }
                    else
                    {
                        GetPacketFactory().ReceivePacketNoAuth_ENet(
                            eNetEvent.packet->data, eNetEvent.packet->dataLength, eNetEvent.peer);
                    }

                    enet_packet_destroy(eNetEvent.packet);
                    break;
                }
                case ENET_EVENT_TYPE_DISCONNECT:
                {
                    CNetwork::HandlePlayerDisconnected(eNetEvent);
                    break;
                }
                case ENET_EVENT_TYPE_NONE:
                    break;
            }
        }
    }

    enet_host_destroy(pENetHost);
    enet_deinitialize();
    printf("[!] : Server Shutdown (ENET_DEINITIALIZE)\n");
    return 0;
}

void CNetwork::HandlePeerConnected(ENetEvent& event)
{
    printf("[Game] : A new client connected from %i.%i.%i.%i:%u.\n", event.peer->address.host & 0xFF,
        (event.peer->address.host >> 8) & 0xFF, (event.peer->address.host >> 16) & 0xFF,
        (event.peer->address.host >> 24) & 0xFF, event.peer->address.port);

    enet_peer_timeout(event.peer, 0, 30000, 60000);  // timeoutLimit, timeoutMinimum, timeoutMaximum
}

void CNetwork::HandlePlayerDisconnected(ENetEvent& event)
{
    CNetworkPlayer* pNetworkPlayer = CNetworkPlayerManager::GetPlayer(event.peer);

    if (pNetworkPlayer == nullptr)
    {
        return;
    }

    // E: captured before the player is deleted (the mission abort depends on it)
    const bool bHostLeftOnMission = pNetworkPlayer->m_bIsHost && pNetworkPlayer->m_bOnMission;

    // F: while a coop side mission is active its owner, not the host, runs the script; a player that belongs to it
    // (owner or participant) is handled by COOP_MISSION_STATE below, not by E's host abort
    const bool bInCoopMission =
        CCoopMission::IsOwner(pNetworkPlayer) || CCoopMission::IsParticipant(pNetworkPlayer);

    // nothing may keep pointing at the player, it is deleted below
    for (auto pVehicle : CNetworkVehicleManager::m_pVehicles)
    {
        for (auto& pOccupant : pVehicle->m_pPlayers)
        {
            if (pOccupant == pNetworkPlayer)
                pOccupant = nullptr;
        }
    }

    if (Packets::Scripts::g_pLastEnExPlayerOwner == pNetworkPlayer)
    {
        Packets::Scripts::g_pLastEnExPlayerOwner = nullptr;
    }

    // B1: give the peds/vehicles the leaving player hosted to a nearby player; the rest is removed as before
    CHandover::HandoverPedsFrom(pNetworkPlayer);
    CHandover::HandoverVehiclesFrom(pNetworkPlayer);

    // no ped/vehicle may keep pointing at the player while it is deleted below
    CHandover::ForgetPlayer(pNetworkPlayer);

    CNetworkPlayerManager::Remove(pNetworkPlayer);

    Packets::System::PlayerDisconnected playerDisconnected{};
    playerDisconnected.payload.SetPlayerId(pNetworkPlayer->m_playerId);
    playerDisconnected.payload.reason = Packets::System::PlayerDisconnected::DISCONNECTION_REASON_NOTHING;
    GetPacketFactory().SendToAll(playerDisconnected);

    printf("[Game] : %s Disconnected.\n", to_string(pNetworkPlayer->m_playerId).c_str());

    // F: a coop side mission owns the script while it is active: the owner leaving closes it for its participants
    // (reason 4), and the host leaving is just one participant less
    CCoopMission::OnPlayerLeft(pNetworkPlayer);

    // E bug 6: he will not answer a save-all that is waiting for him
    CSaveManager::OnPlayerDisconnected(pNetworkPlayer);

    delete pNetworkPlayer;

    // E: a host that was in a coop mission aborts it for the others before anyone else takes over. F: if the leaving
    // host belonged to the coop side mission, that mission owns the script and COOP_MISSION_STATE (reason 4) already
    // told everyone what happened, so there is nothing to abort here
    const bool bAbortMission =
        bHostLeftOnMission && CConfigManager::GetConfigHostLeaveAbort() && !bInCoopMission;
    if (bAbortMission)
    {
        Packets::Scripts::MissionAborted missionAborted{};
        missionAborted.reason = Packets::Scripts::MissionAborted::HOST_LEFT;
        GetPacketFactory().SendToAll(missionAborted);
    }

    CNetworkPlayerManager::AssignHostToFirstPlayer();

    if (bAbortMission)
    {
        if (CNetworkPlayer* pNewHost = CNetworkPlayerManager::GetHost())
        {
            Packets::System::ServerChat chat{};
            ServerTextToWide("Ahora sos el host.", chat.message, ARRAY_SIZE(chat.message));
            GetPacketFactory().Send(chat, pNewHost);
        }
    }
}

void CNetwork::HandlePlayerConnected(ENetPeer* pENetPeer, Packets::System::PlayerConnected& playerConnected)
{
#ifndef _DEBUG
    for (auto* pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (strncmp(pNetworkPlayer->m_Name, playerConnected.payload.name, sizeof(pNetworkPlayer->m_Name)) == 0)
        {
            Packets::System::PlayerDisconnected playerDisconnected{};
            playerDisconnected.payload.playerid = -1;
            playerDisconnected.payload.reason = Packets::System::PlayerDisconnected::DISCONNECTION_REASON_NAME_TAKEN;
            GetPacketFactory().SendPacketNoAuth_ENet(playerDisconnected, pENetPeer);
            enet_peer_disconnect_later(pENetPeer, 0);
            return;
        }
    }
#endif

    uint32_t packedVersion = semver_parse(COOPANDREAS_VERSION, nullptr);
    char buffer[23];
    semver_t playerVersion;
    semver_unpack(playerConnected.payload.version, &playerVersion);
    semver_to_string(&playerVersion, buffer, sizeof(buffer));
    buffer[22] = '\0';

    if (packedVersion != playerConnected.payload.version)
    {
        Packets::System::PlayerDisconnected playerDisconnected{};
        playerDisconnected.payload.playerid = -1;
        playerDisconnected.payload.reason = Packets::System::PlayerDisconnected::DISCONNECTION_REASON_VERSION_MISMATCH;
        playerDisconnected.payload.version = packedVersion;
        GetPacketFactory().SendPacketNoAuth_ENet(playerDisconnected, pENetPeer);
        enet_peer_disconnect_later(pENetPeer, packedVersion);
        return;
    }

    playerid_t newPlayerId = CNetworkPlayerManager::AllocatePlayerId();
    CNetworkPlayer* pNewNetworkPlayer = new CNetworkPlayer(pENetPeer, newPlayerId);
    strcpy_s(pNewNetworkPlayer->m_Name, playerConnected.payload.name);
    CNetworkPlayerManager::Add(pNewNetworkPlayer);

    logger::info("playerid %s name %s version %s", to_string(newPlayerId).c_str(), playerConnected.payload.name, buffer);

    // Send the NEW player TO OLD players
    playerConnected.payload.SetPlayerId(newPlayerId);
    GetPacketFactory().SendToAll(playerConnected, pNewNetworkPlayer);

    // Let the new player know his id
    Packets::System::PlayerHandshake playerHandshake{};
    playerHandshake.yourid = newPlayerId;
    GetPacketFactory().Send(playerHandshake, pNewNetworkPlayer);

    // Send OLD players TO the NEW one
    Packets::System::PlayerConnected oldPlayerConnected{};
    oldPlayerConnected.payload.isAlreadyConnected = true;

    for (auto* pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer->m_playerId == newPlayerId)
        {
            continue;
        }
        oldPlayerConnected.payload.SetPlayerId(pNetworkPlayer->m_playerId);
        strcpy_s(oldPlayerConnected.payload.name, pNetworkPlayer->m_Name);
        GetPacketFactory().Send(oldPlayerConnected, pNewNetworkPlayer);
    }

    for (auto i : CNetworkPlayerManager::m_pPlayers)
    {
        if (i->m_playerId == newPlayerId)
            continue;

        if (i->m_ucSyncFlags.bStatsModified)
        {
            Packets::Players::PlayerStats statsPacket{};
            statsPacket.senderPlayerid = i->m_playerId;
            for (size_t j = 0; j < ARRAY_SIZE(statsPacket.stats); j++)
            {
                statsPacket.stats[j] = i->m_afStats[j];
            }
            GetPacketFactory().Send(statsPacket, pNewNetworkPlayer);
        }

        if (i->m_ucSyncFlags.bClothesModified)
        {
            Packets::Players::RebuildPlayer rebuildPacket{};
            rebuildPacket.senderPlayerid = i->m_playerId;
            rebuildPacket.clothesDesc = i->m_pPedClothesDesc;
            GetPacketFactory().Send(rebuildPacket, pNewNetworkPlayer);
        }

        if (i->m_waypointState.place)
        {
            i->m_waypointState.senderPlayerid = i->m_playerId;
            GetPacketFactory().Send(i->m_waypointState, pNewNetworkPlayer);
        }
    }

    for (auto i : CNetworkVehicleManager::m_pVehicles)
    {
        Packets::Vehicles::VehicleSpawn vehicleSpawnPacket{};
        vehicleSpawnPacket.vehicleid = i->m_vehicleId;
        vehicleSpawnPacket.modelid = i->m_nModelId;
        vehicleSpawnPacket.pos = i->m_vecPosition;
        vehicleSpawnPacket.rot = static_cast<float>(
            i->m_vecRotation.z * (3.141592f / 180.0f));  // convert to radians TODO(v0.3.1-alpha): is this wrong?
        vehicleSpawnPacket.color1 = i->m_nPrimaryColor;
        vehicleSpawnPacket.color2 = i->m_nSecondaryColor;
        GetPacketFactory().Send(vehicleSpawnPacket, pNewNetworkPlayer);

        Packets::Vehicles::VehicleDamage vehicleDamagePacket{};
        vehicleDamagePacket.vehicleid = i->m_vehicleId;
        vehicleDamagePacket.damageManager = i->m_damageManager;
        GetPacketFactory().Send(vehicleDamagePacket, pNewNetworkPlayer);

        for (int component : i->m_pComponents)
        {
            Packets::Vehicles::VehicleComponentAdd vehicleComponentAdd{};
            vehicleComponentAdd.vehicleid = i->m_vehicleId;
            vehicleComponentAdd.componentid = component;
            GetPacketFactory().Send(vehicleComponentAdd, pNewNetworkPlayer);
        }
    }

    for (auto i : CNetworkPedManager::m_pPeds)
    {
        Packets::Peds::PedSpawn packet{};
        packet.pedid = i->m_pedId;
        packet.modelId = i->m_nModelId;
        packet.pos = i->m_vecPos;
        packet.pedType = i->m_nPedType;
        packet.createdBy = i->m_nCreatedBy;
        snprintf(packet.specialModelName, sizeof(packet.specialModelName), "%s", i->m_szSpecialModelName);
        GetPacketFactory().Send(packet, pNewNetworkPlayer);
    }

    // the state this player had last time; its clothes go to everyone right away
    // (the client resends them after applying the state anyway)
    Packets::Players::PlayerPersistState persistState{};
    persistState.enabled = CPersistence::IsEnabled();
    if (persistState.enabled && CPersistence::Load(pNewNetworkPlayer->m_Name, persistState.data))
    {
        persistState.hasData = true;

        pNewNetworkPlayer->m_pPedClothesDesc = persistState.data.clothes;
        pNewNetworkPlayer->m_ucSyncFlags.bClothesModified = true;

        Packets::Players::RebuildPlayer rebuildPacket{};
        rebuildPacket.senderPlayerid = newPlayerId;
        rebuildPacket.clothesDesc = persistState.data.clothes;
        GetPacketFactory().SendToAll(rebuildPacket, pNewNetworkPlayer);

        logger::info("restored the saved state of %s", pNewNetworkPlayer->m_Name);
    }
    GetPacketFactory().Send(persistState, pNewNetworkPlayer);

    // F: a late joiner learns the coop side mission that is active (he is not a participant of it)
    CCoopMission::SendCurrentStateTo(pNewNetworkPlayer);

     if (Packets::Scripts::g_pLastEnExPlayerOwner)
     {
         if (std::find(CNetworkPlayerManager::m_pPlayers.begin(), CNetworkPlayerManager::m_pPlayers.end(),
             Packets::Scripts::g_pLastEnExPlayerOwner) != CNetworkPlayerManager::m_pPlayers.end())
         {
             GetPacketFactory().Send(Packets::Scripts::g_lastEnExData, pNewNetworkPlayer);
         }
    }

    CNetworkPlayerManager::AssignHostToFirstPlayer();
}

void CNetwork::SendPacketNoAuth_ENet(ENetPeer* pENetPeer, const uint8_t* data, int dataSize,
    ePacketChannel packetChannel, ePacketReliability packetReliability)
{
    uint32_t eNetPacketFlags = 0;
    if (packetReliability == ePacketReliability::RELIABLE)
    {
        eNetPacketFlags |= ENET_PACKET_FLAG_RELIABLE;
    }
    else if (packetReliability == ePacketReliability::UNRELIABLE)
    {
        // ...
    }

    ENetPacket* pENetPacket = enet_packet_create(data, dataSize, eNetPacketFlags);
    if (pENetPacket != nullptr)
    {
        if (IsLagSimEnabled())
        {
            SimSend(pENetPeer, static_cast<uint8_t>(packetChannel), pENetPacket,
                packetReliability == ePacketReliability::RELIABLE);
            if (pENetPacket->referenceCount == 0)
                enet_packet_destroy(pENetPacket);
            return;
        }
        enet_peer_send(pENetPeer, static_cast<uint8_t>(packetChannel), pENetPacket);
    }
}

void CNetwork::SendPacket(CNetworkPlayer* pNetworkPlayer, const uint8_t* data, int dataSize,
    ePacketChannel packetChannel, ePacketReliability packetReliability)
{
    assert(pNetworkPlayer != nullptr);

    uint32_t eNetPacketFlags = 0;
    if (packetReliability == ePacketReliability::RELIABLE)
    {
        eNetPacketFlags |= ENET_PACKET_FLAG_RELIABLE;
    }
    else if (packetReliability == ePacketReliability::UNRELIABLE)
    {
        // ...
    }

    ENetPacket* pENetPacket = enet_packet_create(data, dataSize, eNetPacketFlags);
    if (pENetPacket != nullptr)
    {
        if (IsLagSimEnabled())
        {
            SimSend(pNetworkPlayer->m_pPeer, static_cast<uint8_t>(packetChannel), pENetPacket,
                packetReliability == ePacketReliability::RELIABLE);
            if (pENetPacket->referenceCount == 0)
                enet_packet_destroy(pENetPacket);
            return;
        }
        if (enet_peer_send(pNetworkPlayer->m_pPeer, static_cast<uint8_t>(packetChannel), pENetPacket) < 0)
        {
            enet_packet_destroy(pENetPacket);
        }
    }
}

void CNetwork::SendPacketToAll(const uint8_t* data, int dataSize, ePacketChannel packetChannel,
    ePacketReliability packetReliability, CNetworkPlayer* pNetworkPlayerToIgnore)
{
    uint32_t eNetPacketFlags = 0;
    if (packetReliability == ePacketReliability::RELIABLE)
    {
        eNetPacketFlags |= ENET_PACKET_FLAG_RELIABLE;
    }
    else if (packetReliability == ePacketReliability::UNRELIABLE)
    {
        // ...
    }

    ENetPacket* pENetPacket = enet_packet_create(data, dataSize, eNetPacketFlags);
    if (pENetPacket != nullptr)
    {
        for (auto* pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
        {
            if (pNetworkPlayer != pNetworkPlayerToIgnore)
            {
                if (IsLagSimEnabled())
                {
                    SimSend(pNetworkPlayer->m_pPeer, static_cast<uint8_t>(packetChannel), pENetPacket,
                        packetReliability == ePacketReliability::RELIABLE);
                    continue;
                }
                enet_peer_send(pNetworkPlayer->m_pPeer, static_cast<uint8_t>(packetChannel), pENetPacket);
            }
        }

        // enet only frees packets it queued; if nobody received it, free it here
        if (pENetPacket->referenceCount == 0)
        {
            enet_packet_destroy(pENetPacket);
        }
    }
}
