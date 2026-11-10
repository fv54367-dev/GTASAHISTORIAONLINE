#pragma once
#include "../CCustomCommand.h"

class CCommandPutNetworkPlayersInCar : public CCustomCommand
{
public:
    // every player of the mission into a free passenger seat of the car, or an equal car of his own behind it
    static void PutPlayersInCar(CVehicle* pVehicle, bool bMissionBoarding = false);
    static bool HasMissionPassenger(CVehicle* vehicle, bool includeEntering = false);
    static void ProcessPendingBoarding();
    static void ClearPendingBoarding();
    // the authority: every player of the mission gets an equal vehicle parked next to this one (CMissionSyncRules, the
    // objective bike of the original scripts); nobody is put in it. Returns how many were sent.
    static int ParkCopiesNextTo(CVehicle* pVehicle, int guestsPerCopy = 1);
    // a receiver: the parked copy it made (PUT_IN_VEHICLE_SCRIPTED with seat PARKED_COPY_SEAT) keeps a blip until the
    // local player gets on it, and is released then or when the authority's mission ends
    static void AddParkedCopy(int vehicleHandle, CRunningScript* mirrorScript = nullptr);
    static int ParkSharedGuestCar(CVehicle* vehicle, CRunningScript* script, const char* rule = "drive-thru", int perVehicle = 3, bool waitForHost = false);
    static void ProcessParkedCopies();

    static void ProcessGuestVehicles();
    static constexpr int8_t GUEST_DRIVER_SEAT = -3;
    static constexpr int8_t PARKED_COPY_SEAT = -2;

private:
    // Inherited via CCustomCommand
    void Process(CRunningScript* script) override;
};
