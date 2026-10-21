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

// every player sees the same standard CJ (vest, jeans, sneakers, default build) in the cutscenes: building it from each
// player's own clothes showed the other player's clothes and body (2026-10-21, cause not found: the builder at
// 0x5A69D0 keeps shared state). The builder reads fat and muscle from the global stats, so those are swapped meanwhile.
static void __cdecl CClothes__RebuildCutscenePlayer_Standard(CPlayerPed* player, int modelId)
{
    if (!player || !player->m_pPlayerData || !player->m_pPlayerData->m_pPedClothesDesc)
    {
        plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);
        return;
    }

    CPedClothesDesc* pDesc = player->m_pPlayerData->m_pPedClothesDesc;
    const CPedClothesDesc saved = *pDesc;
    const float savedFat = CStats::StatTypesFloat[STAT_FAT];
    const float savedMuscle = CStats::StatTypesFloat[STAT_MUSCLE];

    CPedClothesDesc standard{};
    standard.SetTextureAndModel("VEST", "VEST", 0);
    standard.SetTextureAndModel("JEANSDENIM", "JEANS", 2);
    standard.SetTextureAndModel("SNEAKERBINCBLK", "SNEAKER", 3);
    standard.SetTextureAndModel("PLAYER_FACE", "HEAD", 1);
    *pDesc = standard;
    CStats::StatTypesFloat[STAT_FAT] = 0.0f;
    CStats::StatTypesFloat[STAT_MUSCLE] = 0.0f;

    CMissionMirror::LogEvent("cutscene-clothes standard CJ");
    plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);

    *pDesc = saved;
    CStats::StatTypesFloat[STAT_FAT] = savedFat;
    CStats::StatTypesFloat[STAT_MUSCLE] = savedMuscle;
}

void CutsceneClothesHooks::InjectHooks()
{
    // disabled (2026-10-21, user decision): every player sees his own CJ and clothes in the cutscenes; wearing the
    // authority's clothes showed the wrong textures. Re-enable with the two redirects below.
    (void)&CClothes__RebuildCutscenePlayer_Hook;
    patch::RedirectCall(0x4D5E43, CClothes__RebuildCutscenePlayer_Standard);
    patch::RedirectCall(0x4D5EA3, CClothes__RebuildCutscenePlayer_Standard);
}
