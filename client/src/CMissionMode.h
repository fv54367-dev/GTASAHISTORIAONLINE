#pragma once

#include <string>

// How the local player plays the missions (F1 menu): together with the others (coop, default) or alone (individual).
// Individual: a story marker only asks for him, he is not invited to coop side missions and he ignores the host's launch.
// The others learn it through PLAYER_MISSION_MODE (CNetworkPlayer::m_bIndividualMode). docs/MISIONES_MODO.md
class CMissionMode
{
public:
    static inline bool ms_bIndividual = false;
    static inline int ms_nLocalSweetProgress = -1;
    static inline int ms_nLocalRunningMission = -1;
    static inline uint32_t ms_nLastMismatchTick = 0;
    static inline uint32_t ms_nLastSendTick = 0;
    static inline playerid_t ms_equalizeTarget{};
    static inline uint32_t ms_nEqualizeTick = 0;

    static bool IsIndividual() { return ms_bIndividual; }
    // true when the local player plays alone: he chose it, or every other player did
    static bool IsPlayingAlone();
    // somebody else plays the missions in coop mode
    static bool AnyOtherCoop();

    static void SetIndividual(bool bIndividual);
    // CCore::Init: reads the Sweet progress by itself and tells the others every few seconds (a packet sent before the
    // connection was ready, or lost, would leave the others without it until the next change)
    static void Init();
    // the story mission Sweet's marker starts for a $flag_sweet_mission_counter value ("otra mision" past Cesar Vialpando)
    static std::string GetSweetMissionName(int counter);
    // chat command /mision: which story mission is next for the local player and for the others
    static void ShowNextMissions();
    // chat command /igualar <name>: the local progress of Sweet's missions becomes the one of that player (asks to repeat it)
    static void EqualizeWith(const std::string& playerName);
    // the local $flag_sweet_mission_counter: the others learn it when it changes (read where Sweet's marker is asked)
    static void UpdateSweetProgress(int counter);
    // a coop player (not the local one) whose Sweet progress differs from `localCounter`: false when all agree or are unknown
    static bool FindSweetMismatch(int localCounter, std::string& outName, int& outTheirCounter);
    // 5 seconds message + chat line: the coop mission can't start because the progress is not the same (every 5 s)
    static void ShowProgressMismatch(const std::string& otherName, int theirCounter, int localCounter);
    // the marker's mission is only played alone (Cesar Vialpando) and he is in coop mode: tell him to switch with F1
    static void ShowIndividualOnlyHint();
    // after connecting and when somebody joins: the others (re)learn the local mode
    static void SendLocal();
};
