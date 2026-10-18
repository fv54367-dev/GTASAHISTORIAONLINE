#pragma once
class CNetworkVehicle
{
private:
	CNetworkVehicle() {}
public:
	vehicleid_t m_vehicleId{};
	CVehicle* m_pVehicle = nullptr;
	int m_nModelId = 0;
	char m_nPaintJob = -1;
	bool m_bSyncing = false;
	unsigned char m_nCreatedBy;
	int m_nBlipHandle = -1;
	Packets::Vehicles::VehicleDriverUpdate m_playerDriverSnapshot{};
	CDamageManager m_oldDamageState{};

	// smooth error correction for remote vehicles (see ApplyNetworkPosition / ProcessPositionError)
	CVector m_vecPosError{};
	bool m_bHasPosError = false;
	CVector m_vecRightError{};
	CVector m_vecForwardError{};
	bool m_bHasRotError = false;

	~CNetworkVehicle();
	CNetworkVehicle(vehicleid_t vehicleid, int modelid, CVector pos, float rotation, unsigned char color1, unsigned char color2, unsigned char createdBy);
	bool CreateVehicle(vehicleid_t vehicleid, int modelid, CVector pos, float rotation, unsigned char color1, unsigned char color2);
	bool HasDriver();
	void ApplyNetworkPosition(const CVector& target);
	// right = matrix right (x axis), forward = matrix "up" in plugin-sdk naming (y axis)
	void ApplyNetworkRotation(const CVector& right, const CVector& forward);
	void ProcessPositionError();
	
	static CNetworkVehicle* CreateHosted(CVehicle* vehicle);
};

