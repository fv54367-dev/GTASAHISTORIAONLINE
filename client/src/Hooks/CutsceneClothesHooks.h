#pragma once

// The CJ of a cutscene is built from the clothes of the local player (CClothes::RebuildCutscenePlayer), so every player saw a
// different CJ in the same scene. The one that does not run the mission sees the clothes of the one that does.
class CutsceneClothesHooks
{
public:
    static void InjectHooks();
};
