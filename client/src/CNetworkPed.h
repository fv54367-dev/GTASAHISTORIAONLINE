#pragma once
class CNetworkPed
{
private:
	CNetworkPed() {}
public:
	pedid_t m_pedId{};
	CPed* m_pPed = nullptr;
	bool m_bSyncing = false;
	ePedType m_nPedType;
	unsigned char m_nCreatedBy;
	CVector m_vecVelocity{0.0f, 0.0f, 0.0f};

	// smooth on-foot error correction (smooth-onfoot)
	CVector m_vecPosError{};
	bool m_bHasPosError = false;
	float m_fAimingRotation = 0.0f;
	float m_fCurrentRotation = 0.0f;
	float m_fLookDirection = 0.0f;
	eMoveState m_nMoveState = eMoveState::PEDMOVE_NONE;
	float m_fMoveBlendRatio = 0.0f;
	CAutoPilot m_autoPilot;
	float m_fGasPedal = 0.0f;
	float m_fBreakPedal = 0.0f;
	float m_fSteerAngle = 0.0f;
	float m_fHealth = 100.0f;
	int m_nBlipHandle = -1;
	bool m_bClaimOnRelease = false;

	// stream in/out (see CStreamingSync): a remote ambient ped far away keeps only this record
	int m_nModelId = 0;
	char m_szSpecialModelName[8]{};
	CVector m_vecLastPos{};
	bool m_bStreamedOut = false;

	// interior duplicates (see CStreamingSync): the game ped was destroyed because every player sees the population
	// of his own interior; the record still exists but the stream in must not create it again while the condition holds
	bool m_bSuppressedDuplicate = false;
	unsigned char m_nAreaCode = 0;  // last known interior area (0 = outside or unknown)

	bool CreateGamePed(CVector pos);
	void DestroyGamePed();
	void StreamOut();
	bool StreamIn();
	void SuppressDuplicate(unsigned char areaCode = 0);

	static CNetworkPed* CreateHosted(CPed* ped);
	void WarpIntoVehicleDriver(CVehicle* vehicle);
	void WarpIntoVehiclePassenger(CVehicle* vehicle, int seatid);
	void RemoveFromVehicle(CVehicle* vehicle);
	void ClaimOnRelease();
	void CancelClaim();

	void ApplyWeaponSnapshot(Packets::Players::SWeaponSnapshot& weaponSnapshot);

	CNetworkPed(pedid_t pedid, int modelId, ePedType pedType, CVector pos, unsigned char createdBy, char specialModelName[], bool createNow = true);
	~CNetworkPed();
};

