#pragma once
#include "../CCustomCommand.h"
class CCommandTeleportPlayersToHostSafely :
    public CCustomCommand
{
    // Inherited via CCustomCommand
    void Process(CRunningScript* script) override;

public:
    static void TeleportToHost(CNetworkPlayer** networkPlayers, int playerCount);
    static void ProcessPendingTeleport();
    static void ClearPendingTeleport();
};

class CCommandTeleportAllNetworkPlayersToHost : public CCustomCommand
{
    void Process(CRunningScript* script) override;
};

