#pragma once

// The cutscene CJ (MODEL_CSPLAY) is skinned from the shared "player" TXD, whose textures are not
// rebuilt for cutscenes (CreateSkinnedClump guards the reconstruction with `!bCutscenePlayer`). Since
// the remote player is dressed through the same pipeline, the TXD usually holds his textures and each
// player saw the other player's CJ. The hook forces a full rebuild of the local player first, so each
// player sees his own CJ and clothes (decision 2026-10-21).
class CutsceneClothesHooks
{
public:
    static void InjectHooks();
};
