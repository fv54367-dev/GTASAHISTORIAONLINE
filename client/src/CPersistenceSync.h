#pragma once

#include "network/packets/players.h"

// the server keeps each player's state between sessions (key: nickname);
// it is applied once after connecting and then sent back every few seconds
class CPersistenceSync
{
public:
    static void Reset();
    static void HandleState(Packets::Players::PlayerPersistState* pPacket);
    static void Process(unsigned int tickCount);

private:
    static bool CanApplyOrCollect();
    static void Apply(const Packets::Players::SPersistData& data);
    static bool Collect(Packets::Players::SPersistData& data);
};
