#include "stdafx.h"
#include "CCommandPutNetworkPlayersInCar.h"
#include "CCommandTeleportPlayersToHostSafely.h"
#include <CCoopMission.h>

static constexpr int FALLBACK_MAX_PLAYERS = 3;
static constexpr int MAX_PASSENGER_SEATS = 8;
static constexpr float MIN_CAR_DISTANCE = 5.0f;

// a free spot behind the host car: 7 m, then 13 m, ... alternating a little to the sides
static CVector FindFreeCarPosition(CVehicle* pVehicle, const std::vector<CVector>& usedPositions)
{
	const CVector forward = pVehicle->GetForward();
	const CVector right = pVehicle->GetRight();
	const CVector origin = pVehicle->GetPosition();

	CVector lastPos = origin - forward * 7.0f;
	lastPos.z = origin.z;

	for (int k = 0; k < 8; k++)
	{
		const float distance = 7.0f + 6.0f * (float)k;
		for (int side = -1; side <= 1; side++)
		{
			CVector pos = origin - forward * distance + right * ((float)side * 3.0f);

			bool foundGround = false;
			const float groundZ = CWorld::FindGroundZFor3DCoord(pos.x, pos.y, origin.z + 20.0f, &foundGround, nullptr);
			pos.z = foundGround ? groundZ : origin.z;
			lastPos = pos;

			bool bFree = true;
			for (const CVector& used : usedPositions)
			{
				if (DistanceBetweenPoints(pos, used) < MIN_CAR_DISTANCE)
				{
					bFree = false;
					break;
				}
			}
			if (!bFree)
				continue;

			// ignore the host car itself, we are placing behind it
			if (CWorld::TestSphereAgainstWorld(pos, 3.0f, pVehicle, true, true, true, true, false, false))
				continue;

			return pos;
		}
	}

	return lastPos;
}

void CCommandPutNetworkPlayersInCar::Process(CRunningScript* script)
{
	script->CollectParameters(1);

	if (!CCoopMission::IsScriptAuthority())
		return;

	PutPlayersInCar(CPools::GetVehicle(ScriptParams[0]));
}

void CCommandPutNetworkPlayersInCar::PutPlayersInCar(CVehicle* pVehicle)
{
	CNetworkVehicle* pNetworkVehicle = pVehicle ? CNetworkVehicleManager::GetVehicle(pVehicle) : nullptr;

	// no usable networked car: same as the old teleport next to the host
	if (!pVehicle || pVehicle->m_fHealth <= 0.0f || !pNetworkVehicle)
	{
		CNetworkPlayer* networkPlayers[FALLBACK_MAX_PLAYERS];
		int playerCount = 0;
		for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
		{
			if (playerCount < FALLBACK_MAX_PLAYERS && networkPlayer->m_pPed && CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
				networkPlayers[playerCount++] = networkPlayer;
		}
		CCommandTeleportPlayersToHostSafely::TeleportToHost(networkPlayers, playerCount);
		return;
	}

	const vehicleid_t vehicleid = pNetworkVehicle->m_vehicleId;
	const uint16_t model = (uint16_t)pVehicle->m_nModelIndex;
	const float heading = pVehicle->GetHeading();
	const uint8_t color1 = (uint8_t)pVehicle->m_nPrimaryColor;
	const uint8_t color2 = (uint8_t)pVehicle->m_nSecondaryColor;

	bool reservedSeats[MAX_PASSENGER_SEATS] = {};
	std::vector<CVector> createdCarPositions;

	for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
	{
		if (!networkPlayer->m_pPed || !CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
			continue;

		Packets::Scripts::PutInVehicleScripted packet{};
		packet.playerid = networkPlayer->m_playerId;
		packet.vehicleid = vehicleid;
		packet.model = model;
		packet.heading = heading;
		packet.color1 = color1;
		packet.color2 = color2;

		int seat = -1;
		for (int i = 0; i < pVehicle->m_nMaxPassengers && i < MAX_PASSENGER_SEATS; i++)
		{
			if (!reservedSeats[i] && pVehicle->m_apPassengers[i] == nullptr)
			{
				seat = i;
				break;
			}
		}

		if (seat >= 0)
		{
			reservedSeats[seat] = true;
			packet.seat = (int8_t)seat;
			packet.pos = pVehicle->GetPosition();
		}
		else
		{
			packet.seat = -1;
			packet.pos = FindFreeCarPosition(pVehicle, createdCarPositions);
			createdCarPositions.push_back(packet.pos);
		}

		GetPacketFactory().Send(packet);
	}
}
