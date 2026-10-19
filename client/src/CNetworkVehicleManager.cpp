#include "stdafx.h"
#include "CNetworkVehicle.h"
#include <CAutomobile.h>
#include <CKeySync.h>
#include "CNetworkVehicleManager.h"

// a mission vehicle owned by this client (created by its own SCM), not a remote copy
static bool IsLocalMissionVehicle(CVehicle* vehicle)
{
	CNetworkVehicle* networkVehicle = CNetworkVehicleManager::GetVehicle(vehicle);
	return networkVehicle == nullptr || networkVehicle->m_bSyncing;
}

static bool IsLocalMissionVehicleNear(const CVector& pos, float radius)
{
	for (auto vehicle : CPools::ms_pVehiclePool)
	{
		if (!vehicle || vehicle->m_nCreatedBy != MISSION_VEHICLE || !IsLocalMissionVehicle(vehicle))
			continue;

		if (DistanceBetweenPoints(vehicle->GetPosition(), pos) <= radius)
			return true;
	}

	return false;
}

CNetworkVehicle* CNetworkVehicleManager::GetVehicle(vehicleid_t vehicleid)
{
	if (!vehicleid.valid())
		return nullptr;

	for (int i = 0; i != m_pVehicles.size(); i++)
	{
		if (m_pVehicles[i]->m_vehicleId == vehicleid)
		{
			return m_pVehicles[i];
		}
	}
	return nullptr;
}
CNetworkVehicle* CNetworkVehicleManager::GetVehicle(CEntity* vehicle)
{
	// streamed out vehicles have no game vehicle, never match them with a null entity
	if (vehicle == nullptr)
		return nullptr;

	for (int i = 0; i != m_pVehicles.size(); i++)
	{
		if (m_pVehicles[i]->m_pVehicle == vehicle)
		{
			return m_pVehicles[i];
		}
	}

	return nullptr;
}

void CNetworkVehicleManager::Add(CNetworkVehicle* vehicle)
{
	CNetworkVehicleManager::m_pVehicles.push_back(vehicle);
}

void CNetworkVehicleManager::Remove(CNetworkVehicle* vehicle)
{
	auto it = std::find(m_pVehicles.begin(), m_pVehicles.end(), vehicle);
	if (it != m_pVehicles.end())
	{
		m_pVehicles.erase(it);
	}
}

void CNetworkVehicleManager::UpdateDriver(CVehicle* pVehicle)
{
	if (auto pNetworkVehicle = CNetworkVehicleManager::GetVehicle(pVehicle))
	{
		Packets::Vehicles::VehicleDriverUpdate vehicleDriverUpdate{};
		CPlayerPed* pPlayerPed = FindPlayerPed(0);
		if (pPlayerPed == nullptr || pVehicle->m_matrix == nullptr)
			return;

		vehicleDriverUpdate.vehicleid = pNetworkVehicle->m_vehicleId;
		vehicleDriverUpdate.radioStation = AudioEngine.IsVehicleRadioActive() ? AudioEngine.GetCurrentRadioStationID() : -1;
		if (pVehicle->m_pTrailer)
		{
			if (auto pNetworkTrailer = CNetworkVehicleManager::GetVehicle(pVehicle->m_pTrailer))
				vehicleDriverUpdate.trailerid = pNetworkTrailer->m_vehicleId;
		}
		vehicleDriverUpdate.pos = pVehicle->m_matrix->pos;
		vehicleDriverUpdate.roll = pVehicle->m_matrix->right;
		vehicleDriverUpdate.rot = pVehicle->m_matrix->up;
		vehicleDriverUpdate.velocity = pVehicle->m_vecMoveSpeed;
		vehicleDriverUpdate.turnSpeed = pVehicle->m_vecTurnSpeed;

		CWeapon& weapon = pPlayerPed->GetWeapon();
		vehicleDriverUpdate.playerWeapon.iWeaponType = weapon.m_eWeaponType;
		vehicleDriverUpdate.playerWeapon.iWeaponState = weapon.m_nState;
		vehicleDriverUpdate.playerWeapon.nAmmo = weapon.m_nAmmoInClip;

		vehicleDriverUpdate.playerHealth.iHealth = static_cast<uint8_t>(std::clamp(pPlayerPed->m_fHealth, 0.0f, 255.0f));
		vehicleDriverUpdate.playerHealth.iArmour = static_cast<uint8_t>(std::clamp(pPlayerPed->m_fArmour, 0.0f, 255.0f));
		CKeySync::CollectState(vehicleDriverUpdate.playerKeys);

		vehicleDriverUpdate.color1 = pVehicle->m_nPrimaryColor;
		vehicleDriverUpdate.color2 = pVehicle->m_nSecondaryColor;

		vehicleDriverUpdate.health = pVehicle->m_fHealth;

		vehicleDriverUpdate.paintjob = pVehicle->GetRemapIndex();

		if (pVehicle->m_nVehicleType == VEHICLE_AUTOMOBILE)
		{
			CAutomobile* pAutomobile = (CAutomobile*)pVehicle;
			vehicleDriverUpdate.miscComponentAngle = pAutomobile->m_wMiscComponentAngle;
		}

		if (pVehicle->m_nVehicleType == VEHICLE_BIKE)
		{
			CBike* pBike = (CBike*)pVehicle;
			vehicleDriverUpdate.bikeLean = pBike->m_rideAnimData.m_fDesiredLeanAngle;
		}

		if (pVehicle->m_nVehicleSubType == VEHICLE_PLANE)
		{
			CPlane* pPlane = (CPlane*)pVehicle;
			vehicleDriverUpdate.planeGearState = pPlane->m_fLandingGearStatus;
		}

		vehicleDriverUpdate.locked = pVehicle->m_eDoorLock;

		GetPacketFactory().Send(vehicleDriverUpdate);
	}
}

void CNetworkVehicleManager::UpdateIdle()
{
	CNetworkVehicleManager::RemoveHostedUnused();

	// a ghosted remote mission vehicle gets its collision back once it is far from our own mission vehicles
	for (auto pNetworkVehicle : m_pVehicles)
	{
		if (!pNetworkVehicle->m_bGhost)
			continue;

		CVehicle* pVehicle = pNetworkVehicle->m_pVehicle;
		if (pVehicle == nullptr)
			continue;

		if (IsLocalMissionVehicleNear(pVehicle->GetPosition(), 6.0f))
		{
			pVehicle->m_bUsesCollision = false;
		}
		else
		{
			pVehicle->m_bUsesCollision = true;
			pNetworkVehicle->m_bGhost = false;
		}
	}

	for (auto pNetworkVehicle : m_pVehicles)
	{
		CVehicle* pVehicle = pNetworkVehicle->m_pVehicle;
		if (pVehicle == nullptr)
			continue;

		if (pNetworkVehicle->m_bSyncing && !pNetworkVehicle->HasDriver())
		{
			Packets::Vehicles::VehicleIdleUpdate packet{};
			packet.vehicleid = pNetworkVehicle->m_vehicleId;

			packet.pos = pVehicle->m_matrix->pos;
			packet.roll = pVehicle->m_matrix->right;
			packet.rot = pVehicle->m_matrix->up;
			packet.velocity = pVehicle->m_vecMoveSpeed;
			packet.turnSpeed = pVehicle->m_vecTurnSpeed;
			packet.color1 = pVehicle->m_nPrimaryColor;
			packet.color2 = pVehicle->m_nSecondaryColor;
			packet.health = pVehicle->m_fHealth;
			packet.paintjob = pVehicle->GetRemapIndex();

			if (CUtil::GetVehicleType(pVehicle) == eVehicleType::VEHICLE_PLANE)
			{
				CPlane* plane = (CPlane*)pVehicle;
				packet.planeGearState = plane->m_fLandingGearStatus;
			}

			packet.locked = pVehicle->m_eDoorLock;
			GetPacketFactory().Send(packet);
		}
	}
}

void CNetworkVehicleManager::UpdateDoors()
{
	for (auto pNetworkVehicle : m_pVehicles)
	{
		if (!pNetworkVehicle->m_bSyncing)
			continue;

		CVehicle* pVehicle = pNetworkVehicle->m_pVehicle;
		if (pVehicle == nullptr || !pVehicle->IsVTableValid() || pVehicle->m_nVehicleType != VEHICLE_AUTOMOBILE)
			continue;

		uint8_t ratios[6]{};
		bool changed = false;

		for (int i = 0; i < 6; i++)
		{
			float openRatio = std::clamp(pVehicle->GetDooorAngleOpenRatio((eDoors)i), 0.0f, 1.0f);
			ratios[i] = (uint8_t)(openRatio * 255.0f + 0.5f);

			if (!pNetworkVehicle->m_bHasSentDoorRatios)
			{
				if (ratios[i] > 12)
					changed = true;
			}
			else if (std::abs((int)ratios[i] - (int)pNetworkVehicle->m_anSentDoorRatios[i]) > 12)
			{
				changed = true;
			}
		}

		if (!pNetworkVehicle->m_bHasSentDoorRatios)
		{
			memcpy(pNetworkVehicle->m_anSentDoorRatios, ratios, sizeof(ratios));
			pNetworkVehicle->m_bHasSentDoorRatios = true;
		}

		if (!changed)
			continue;

		Packets::Vehicles::VehicleDoors packet{};
		packet.vehicleid = pNetworkVehicle->m_vehicleId;
		memcpy(packet.ratio, ratios, sizeof(ratios));
		GetPacketFactory().Send(packet);

		memcpy(pNetworkVehicle->m_anSentDoorRatios, ratios, sizeof(ratios));
	}
}

void CNetworkVehicleManager::UpdatePassenger(CVehicle* pVehicle, CPlayerPed* pPlayerPed)
{
	 CNetworkVehicle* pNetworkVehicle = CNetworkVehicleManager::GetVehicle(pVehicle);
	 if (pNetworkVehicle)
	 {
		 Packets::Vehicles::VehiclePassengerUpdate packet{};

		 CWeapon& weapon = pPlayerPed->GetWeapon();
		 packet.playerWeapon.iWeaponType = weapon.m_eWeaponType;
		 packet.playerWeapon.iWeaponState = weapon.m_nState;
		 packet.playerWeapon.nAmmo = weapon.m_nAmmoInClip;

		 packet.playerHealth.iHealth = static_cast<uint8_t>(std::clamp(pPlayerPed->m_fHealth, 0.0f, 255.0f));
		 packet.playerHealth.iArmour = static_cast<uint8_t>(std::clamp(pPlayerPed->m_fArmour, 0.0f, 255.0f));
		 CKeySync::CollectState(packet.playerKeys);

		 packet.vehicleid = pNetworkVehicle->m_vehicleId;
		 packet.driveby = CDriveBy::IsPedInDriveby(pPlayerPed);

		 for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
		 {
			 if (pVehicle->m_apPassengers[i] == pPlayerPed)
			 {
				 packet.seatid = i;
				 break;
			 }
		 }
		 GetPacketFactory().Send(packet);
	 }
}

vehicleid_t CNetworkVehicleManager::AllocateVehicleId()
{
	assert(CNetworkPlayerManager::m_localPlayerId.valid());
	return vehicleid_t(CNetworkPlayerManager::m_localPlayerId, ms_nNextVehicleId++);
}

void CNetworkVehicleManager::ResetIdAllocator()
{
	ms_nNextVehicleId = 1;
}

void CNetworkVehicleManager::RemoveHostedUnused()
{
	for (auto it = CNetworkVehicleManager::m_pVehicles.begin(); it != CNetworkVehicleManager::m_pVehicles.end();)
	{
		if ((*it)->m_bSyncing)
		{
			CVehicle* vehicle = (*it)->m_pVehicle;
			if (!IsVehiclePointerValid(vehicle))
			{
				delete* it;
				it = m_pVehicles.erase(it);
				continue;
			}
		}
		++it;
	}
}

struct SPendingComponent
{
    vehicleid_t vehicleid;
    int componentId;
    uint32_t requestedAt;
};
static std::vector<SPendingComponent> ms_pendingComponents;

void CNetworkVehicleManager::AddPendingComponent(vehicleid_t vehicleid, int componentId)
{
    ms_pendingComponents.push_back({vehicleid, componentId, GetTickCount()});
}

void CNetworkVehicleManager::ProcessPendingComponents()
{
    for (auto it = ms_pendingComponents.begin(); it != ms_pendingComponents.end();)
    {
        bool done = GetTickCount() - it->requestedAt > 5000;  // give up, the model never came

        if (!done && CStreaming::HasVehicleUpgradeLoaded(it->componentId))
        {
            CNetworkVehicle* pNetworkVehicle = GetVehicle(it->vehicleid);
            CVehicle* pVehicle = pNetworkVehicle ? pNetworkVehicle->m_pVehicle : nullptr;
            if (pVehicle && pVehicle->IsVTableValid())
                pVehicle->AddVehicleUpgrade(it->componentId);
            done = true;
        }

        it = done ? ms_pendingComponents.erase(it) : it + 1;
    }
}

void CNetworkVehicleManager::UpdateDamageSync()
{
	for (auto pNetworkVehicle : m_pVehicles)
	{
		if (pNetworkVehicle->m_bSyncing)
		{
			CVehicle* pVehicle = pNetworkVehicle->m_pVehicle;
			if (pVehicle && pVehicle->m_nVehicleType == VEHICLE_AUTOMOBILE)
			{
				CAutomobile* pAutomobile = (CAutomobile*)pVehicle;
				if (pNetworkVehicle->m_oldDamageState != pAutomobile->m_damageManager)
				{
					pNetworkVehicle->m_oldDamageState = pAutomobile->m_damageManager;
					Packets::Vehicles::VehicleDamage packet{};
					packet.vehicleid = pNetworkVehicle->m_vehicleId;
					packet.damageManager = pAutomobile->m_damageManager;
					GetPacketFactory().Send(packet);
				}
			}
		}
	}
}