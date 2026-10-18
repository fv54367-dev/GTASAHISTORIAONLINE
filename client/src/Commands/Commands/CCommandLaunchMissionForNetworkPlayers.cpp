#include "stdafx.h"
#include "CCommandLaunchMissionForNetworkPlayers.h"

void CCommandLaunchMissionForNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(1);
    int missionId = ScriptParams[0];

    if (!CLocalPlayer::m_bIsHost)
        return;

    if (missionId < 0 || missionId > 200)
        return;

    Packets::Scripts::LaunchMissionLocal packet{};
    packet.missionId = missionId;
    GetPacketFactory().Send(packet);
}
