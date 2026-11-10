#include "stdafx.h"
#include "CutsceneClothesHooks.h"
#include <CPedClothesDesc.h>

// Root cause (2026-11-10): CClothesBuilder::CreateSkinnedClump (0x5A69D0) never rebuilds the textures of
// the shared "player" TXD for the cutscene player (the reconstruction is guarded by `!bCutscenePlayer`),
// so the CJ of the cutscene (MODEL_CSPLAY) is skinned with whatever textures the TXD was left with. The
// remote player is dressed through the same pipeline (CNetworkPlayer.cpp and CPersistenceSync.cpp call
// CClothes::RebuildPlayer on his ped), so the TXD usually holds the OTHER player's textures: each machine
// showed the other player's CJ in the cutscene, deformed by geometry blended with the local fat/muscle
// stats over foreign textures. CClothes::RebuildPlayerIfNeeded only fires when fat/muscle changed, so
// the game never cleans the TXD before a cutscene.
// Fix: force a full rebuild of the LOCAL player first; that rebuilds the TXD with the local player's
// clothes and stats, and every player sees his own CJ again (user decision 2026-10-21). The game itself
// runs RebuildPlayer at this same point when the stats changed (via RebuildPlayerIfNeeded), so the
// timing is proven safe. History: swapping in the authority's descriptor kept the TXD contaminated and
// showed wrong textures (2026-10-21, disabled); the standard-CJ workaround normalized the descriptor but
// not the TXD, so the guest still saw the host's free-mode CJ.
static void __cdecl CClothes__RebuildCutscenePlayer_OwnClothes(CPlayerPed* player, int modelId)
{
    if (player && player->m_pPlayerData && player->m_pPlayerData->m_pPedClothesDesc)
    {
        CClothes::RebuildPlayer(player, false);
    }

    plugin::Call<0x5A8270, CPlayerPed*, int>(player, modelId);
}

void CutsceneClothesHooks::InjectHooks()
{
    patch::RedirectCall(0x4D5E43, CClothes__RebuildCutscenePlayer_OwnClothes);
    patch::RedirectCall(0x4D5EA3, CClothes__RebuildCutscenePlayer_OwnClothes);
}
