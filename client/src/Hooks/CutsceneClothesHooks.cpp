#include "stdafx.h"
#include "CutsceneClothesHooks.h"
#include "CCoopMission.h"
#include "CMissionMirror.h"
#include <CPedClothesDesc.h>

// the player whose script runs the mission: the owner of the coop mission that runs, the host otherwise (see
// CCoopMission::IsScriptAuthority); null when it is this game
static CNetworkPlayer* FindAuthorityPlayer()
{
    if (CCoopMission::IsScriptAuthority())
        return nullptr;

    if (CCoopMission::IsRunning())
        return CNetworkPlayerManager::GetPlayer(CCoopMission::GetOwnerId());

    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (pNetworkPlayer && pNetworkPlayer->m_bIsHost)
            return pNetworkPlayer;
    }

    return nullptr;
}

// CClothes::RebuildCutscenePlayer 0x5A8270 (cdecl: the player ped and the cutscene model id) is called at 0x4D5E43 and
// 0x4D5EA3 by the cutscene manager. It builds the model from the player's clothes descriptor, so that one is swapped for the
// authority's while it runs (it keeps the local fat and muscle stats) and put back after.
static void __cdecl CClothes__RebuildCutscenePlayer_Hook(CPlayerPed* player, int modelId)
{
    CNetworkPlayer* pAuthority = FindAuthorityPlayer();

    if (pAuthority && player && player->m_pPlayerData && player->m_pPlayerData->m_pPedClothesDesc)
    {
        CPedClothesDesc* pDesc = player->m_pPlayerData->m_pPedClothesDesc;
        const CPedClothesDesc saved = *pDesc;
        *pDesc = pAuthority->m_pPedClothesDesc;
        plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);
        *pDesc = saved;
        return;
    }

    plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);
}

// diagnostics only: logs whose clothes the cutscene CJ is built with, then runs the original
static void __cdecl CClothes__RebuildCutscenePlayer_Log(CPlayerPed* player, int modelId)
{
    char line[200];
    unsigned int torso = 0;
    if (player && player->m_pPlayerData && player->m_pPlayerData->m_pPedClothesDesc)
        torso = player->m_pPlayerData->m_pPedClothesDesc->m_anTextureKeys[0];
    sprintf_s(line, "cutscene-clothes model=%d isLocal=%d torsoKey=%08x fat=%.0f muscle=%.0f", modelId, player == FindPlayerPed(0) ? 1 : 0, torso,
        CStats::GetStatValue(STAT_FAT), CStats::GetStatValue(STAT_MUSCLE));
    CMissionMirror::LogEvent(line);
    plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);
}

void CutsceneClothesHooks::InjectHooks()
{
    // disabled (2026-10-21, user decision): every player sees his own CJ and clothes in the cutscenes; wearing the
    // authority's clothes showed the wrong textures. Re-enable with the two redirects below.
    (void)&CClothes__RebuildCutscenePlayer_Hook;
    patch::RedirectCall(0x4D5E43, CClothes__RebuildCutscenePlayer_Log);
    patch::RedirectCall(0x4D5EA3, CClothes__RebuildCutscenePlayer_Log);
}
