#include "network/packet_types.h"
#include "network/packets/scripts.h"
#include "stdafx.h"
#include "CStoryProgress.h"
#include "CMirrorBlips.h"

PACKET_HANDLER(ePacketType::PLAYER_MISSION_MODE, Packets::Scripts::PlayerMissionMode* pMode)
{
    CNetworkPlayer* pNetworkPlayer = CNetworkPlayerManager::GetPlayer(pMode->playerId);
    if (pNetworkPlayer == nullptr)
        return;

    pNetworkPlayer->m_nSweetProgress = pMode->sweetProgress;
    pNetworkPlayer->m_nRunningMission = pMode->runningMission;
    memcpy(pNetworkPlayer->m_anChainProgress, pMode->chainProgress, sizeof(pNetworkPlayer->m_anChainProgress));

    if (pNetworkPlayer->m_bIndividualMode == pMode->individual)
        return;

    pNetworkPlayer->m_bIndividualMode = pMode->individual;

    // back to coop: the script authority sends him its mission's blips again (he dropped them, CMirrorBlips)
    if (!pMode->individual)
        CMirrorBlips::OnPlayerJoined(pNetworkPlayer->m_playerId);

    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} " + pNetworkPlayer->GetName() +
                      (pMode->individual ? " juega las misiones en modo individual." : " juega las misiones en modo coop."));
}

PACKET_HANDLER(ePacketType::STORY_PROGRESS_SYNC, Packets::Scripts::StoryProgressSync* pProgress)
{
    CStoryProgress::Apply(*pProgress);
}
