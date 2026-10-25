#pragma once
#include "../CCustomCommand.h"

class CCommandPutNetworkPlayersInCar : public CCustomCommand
{
public:
    // every player of the mission into a free passenger seat of the car, or an equal car of his own behind it
    // (also CMissionSyncRules, when the host gets into a mission vehicle with the original scripts)
    static void PutPlayersInCar(CVehicle* pVehicle);

private:
    // Inherited via CCustomCommand
    void Process(CRunningScript* script) override;
};
