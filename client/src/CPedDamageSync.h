#pragma once

class CNetworkPed;

// ped-damage-authority: one authority per NPC. Its syncer decides its health and its death, and decides whether its
// NPCs hurt a player. A copy only takes the damage of the local player, measures it and reports it (PED_DAMAGE); the
// shots replayed from other players and from the copies' own weapons draw, but hurt nobody by themselves.
class CPedDamageSync
{
public:
    // a copy the local player hurt is not healed back by its syncer for this long (ms)
    static constexpr uint32_t LOCAL_DAMAGE_WINDOW = 1500;
    // a copy dead here whose syncer keeps it alive is rebuilt after this long (ms)
    static constexpr uint32_t DEAD_MISMATCH_TIME = 1000;

    // inside the replay of another player's shot (PLAYER_BULLET_SHOT)
    static inline bool ms_bReplayingRemoteShot = false;

    static bool IsEnabled();

    // CEventDamage::AffectsPed (see DamageHooks): before and after the game's own answer
    static bool ShouldDiscard(void* event, CPed* ped);
    static void OnAccepted(void* event, CPed* ped);

    // once per frame, after the game applied the damage and before the next packets are read
    static void Flush();
    static void ProcessCopy(CNetworkPed* networkPed);
    static void AddReplayBlood(CEntity* victim, CColPoint& colPoint, int incrementalHit);

    static void HandleDamage(Packets::Peds::PedDamage& packet);
    static void HandleHitPlayer(Packets::Peds::PedHitPlayer& packet);
};
