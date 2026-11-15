#pragma once

#include "network/ids.h"
#include "network/packets/divergence.h"

#include <cstdint>
#include <map>
#include <unordered_map>
#include <utility>

class CNetworkPlayer;

// divergence-check (PLAN_COOP F9): each client reports, per server-time slot, what it has of every network vehicle and
// ped. When two players reported the same slot, every entity one of them syncs is compared with the other's copy
// (missing near him, position, dead, in a vehicle, health). A difference that lasts 2 slots is written to
// logs\divergence.log with the slot where it started and both entries; its end too. Only observes.
// Switch `divergence-check` (server-config.ini).
class CDivergenceCheck
{
public:
    static void OnReport(Packets::Divergence::DivergenceReport* pReport, CNetworkPlayer* pPlayer);
    static void ForgetPlayer(CNetworkPlayer* pPlayer);

private:
    using Entry = Packets::Divergence::DivergenceEntry;
    using Key = std::pair<uint64_t, uint8_t>;  // packed id, kind
    struct SReport
    {
        uint32_t slot = 0;
        bool bComplete = false;
        std::map<Key, Entry> entries;
    };
    struct SPlayerReports
    {
        SReport building;
        SReport done[2];  // the last two complete slots, newest first
    };
    struct SStreak
    {
        uint32_t firstSlot = 0;
        uint32_t lastSlot = 0;
        int slots = 0;
        bool bLogged = false;
        const char* reason = "";
    };

    static void Compare(playerid_t a, const SReport& ra, playerid_t b, const SReport& rb);
    static void CompareOne(const Key& key, playerid_t owner, const Entry& ownerEntry, playerid_t copy,
        const Entry* copyEntry, uint32_t slot);
    static const SReport* FindDone(const SPlayerReports& reports, uint32_t slot);
    static void Log(const char* format, ...);

    static inline std::unordered_map<playerid_t, SPlayerReports> ms_reports;
    // (entity, copy player) -> its current difference
    static inline std::map<std::pair<Key, uint32_t>, SStreak> ms_streaks;
    static inline uint32_t ms_nCompared = 0;
    static inline uint32_t ms_nDivergent = 0;
    static inline uint32_t ms_nSummarySlot = 0;
};
