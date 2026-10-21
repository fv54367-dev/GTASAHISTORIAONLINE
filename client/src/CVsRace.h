#pragma once

// VS race (docs/MISIONES_MODO.md): two or more players run the race mission (CPRACE, id 35) at the same time, each in his own
// game. While that lasts the world is empty of NPCs for the local player: no pedestrians, no traffic, no police, and the ones
// that were around are removed. Only the players in the race count, the others (in other missions or free roaming) are not
// asked anything. The mission ids travel in PLAYER_MISSION_MODE (CNetworkPlayer::m_nRunningMission).
class CVsRace
{
public:
    static void Init();
    // the local player runs the race and so does another one
    static bool IsActive();

private:
    static void Process();
    static void Enter();
    static void Exit();
    static void Reassert();
    static void HideNpcRacersAndSeparate();

    static inline bool ms_bActive = false;
    static inline uint32_t ms_nLastClearTick = 0;
    static inline uint32_t ms_nLastLogTick = 0;
    static inline float ms_fPedDensity = 1.0f;
    static inline float ms_fCarDensity = 1.0f;
    static inline unsigned char ms_bEmergency = 1;
    static inline unsigned int ms_nMaxWanted = 6;
};
