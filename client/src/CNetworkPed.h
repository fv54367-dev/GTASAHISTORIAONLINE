#pragma once
class CAnimBlendAssociation;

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

	// task / animation sync (npc-task-sync)
	uint8_t m_nTaskSerial = 0;  // last serial sent (hosted) or received (remote copy)
	bool m_bHasTaskSerial = false;
	// hosted: last state sent, to only send changes
	bool m_bHasSentTaskState = false;
	uint16_t m_nLastSentTaskType = 0;
	bool m_bLastSentHasVehicle = false;
	vehicleid_t m_nLastSentVehicleId{};
	int8_t m_nLastSentSeat = -1;
	int8_t m_nLastSentDoor = 0;
	bool m_bLastSentHasAnim = false;
	uint16_t m_nLastSentAnimGroup = 0;
	uint16_t m_nLastSentAnimId = 0;
	uint32_t m_nLastTaskStateSentAt = 0;
	// remote copy: the association we blended ourselves (validated against the clump before touching it)
	CAnimBlendAssociation* m_pSyncedAnim = nullptr;
	uint16_t m_nSyncedAnimGroup = 0;
	uint16_t m_nSyncedAnimId = 0;
	// remote copy: anim block we keep referenced while the association plays (-1 if we hold no reference)
	int m_nSyncedAnimBlock = -1;
	// remote copy: while the enter / leave car task runs, the position sync must not move it (max 5 s)
	uint32_t m_nSkipPosSyncUntil = 0;
	bool m_bTaskSyncExpectInside = false;

	bool CreateGamePed(CVector pos);
	void DestroyGamePed();
	void StreamOut();
	bool StreamIn();
	// B2 handover: let the game destroy the ped but keep the record as a remote streamed out copy, and tell the
	// server to give it to another player (see CConfigLoader::ms_bHandover / WorldHooks)
	void Release();
	void SuppressDuplicate(unsigned char areaCode = 0);

	void UpdateTaskSync();
	void ApplyTaskState(Packets::Peds::PedTaskState& packet);
	bool IsPosSyncSkipped();
	void StopSyncedAnimation();
	void ReleaseSyncedAnimBlock();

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

