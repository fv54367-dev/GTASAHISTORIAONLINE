#pragma once

// How the local player plays the missions (F1 menu): together with the others (coop, default) or alone (individual).
// Individual: a story marker only asks for him, he is not invited to coop side missions and he ignores the host's launch.
// The others learn it through PLAYER_MISSION_MODE (CNetworkPlayer::m_bIndividualMode). docs/MISIONES_MODO.md
class CMissionMode
{
public:
    static inline bool ms_bIndividual = false;

    static bool IsIndividual() { return ms_bIndividual; }
    // true when the local player plays alone: he chose it, or every other player did
    static bool IsPlayingAlone();
    // somebody else plays the missions in coop mode
    static bool AnyOtherCoop();

    static void SetIndividual(bool bIndividual);
    // after connecting and when somebody joins: the others (re)learn the local mode
    static void SendLocal();
};
