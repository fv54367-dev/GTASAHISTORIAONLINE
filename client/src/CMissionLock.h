#pragma once

// One player per mission id (docs/REQUISITOS.md 1): the server keeps who is playing which mission; a player that starts a
// mission somebody else is playing gets it ended right away with a message. Other missions are not affected.
class CMissionLock
{
public:
    static constexpr int MAX_MISSIONS = 201;

    // a mission script was just launched by load_and_launch_mission; true = it was ended (somebody else has that mission)
    static bool OnMissionStarted(int missionId, CRunningScript* pScript);
    // the mission this game was playing is over (passed, failed or abandoned)
    static void OnMissionEnded();
    static void HandleState(int missionId, bool locked, playerid_t ownerId);
    static void Reset();

private:
    static void AbortMission(CRunningScript* pScript);
    static void ShowBlocked(playerid_t ownerId);

    inline static playerid_t ms_owner[MAX_MISSIONS]{};
    inline static int ms_nMyMission = -1;
    inline static CRunningScript* ms_pMyScript = nullptr;
    inline static uint32_t ms_nLastMessageTick = 0;
};
