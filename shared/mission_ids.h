#pragma once

// Mission ids of `DEFINE MISSION` in scm/main.txt. The mission lock (docs/REQUISITOS.md 1) only covers story missions:
// side missions, minigames and schools can be played by several players at once, even the same one.
inline bool IsSideMissionId(int missionId)
{
    return (missionId >= 3 && missionId <= 9)  // video games, pool, lowrider (bet and dance)
        || missionId == 35                     // race tournament / 8-track / dirt track
        || missionId == 71                     // Back to School
        || missionId == 83                     // Learning to Fly
        || (missionId >= 113 && missionId <= 134);  // shooting range, gyms, trucking .. sub-missions, courier, stunts
}
