#pragma once
#include "../CCustomCommand.h"

class CCommandPutNetworkPlayersInCar : public CCustomCommand
{
    // Inherited via CCustomCommand
    void Process(CRunningScript* script) override;
};
