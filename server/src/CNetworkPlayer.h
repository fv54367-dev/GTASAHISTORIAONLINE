#pragma once

#include "enet/enet.h"

#include "CVector.h"
#include "CNetwork.h"
#include <string>
#include <network/ids.h>
#include <network/packets/players.h>
#include <CPedClothesDesc.h>
class CNetworkPed;
class CNetworkPlayer
{
public:
    CNetworkPlayer(ENetPeer* peer, playerid_t playerid);

    std::string GetName();

    ENetPeer* m_pPeer;
    playerid_t m_playerId;
    char m_Name[32 + 1] = {0};
    bool m_bIsHost = false;
    // E: whether the host has a coop mission running (from ON_MISSION_FLAG_SYNC); a host that leaves with it active
    // aborts the mission for everyone
    bool m_bOnMission = false;
    int8_t m_nSeatId = -1;
    vehicleid_t m_vehicleId{};
    bool m_bCorrectVersion = false;
    float m_afStats[14]{};
    Packets::Players::PlayerPlaceWaypoint m_waypointState{};
    CPedClothesDesc m_pPedClothesDesc{};

    // B1: where the server last saw the player (updated by his on-foot / driver / passenger updates)
    CVector m_vecPos{};
    uint8_t m_nAreaCode = 0;
    uint32_t m_nPosTime = 0;  // g_serverTime (ms) of the last position update

    struct
    {
        uint8_t bStatsModified : 1;
        uint8_t bClothesModified : 1;
    } m_ucSyncFlags{};
    std::vector<CNetworkPed*> m_vPedClaims;

    void RemoveFromVehicle();

    ~CNetworkPlayer() = default;
};