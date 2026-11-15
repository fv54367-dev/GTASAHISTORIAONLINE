#pragma once

// divergence-check (PLAN_COOP F9): once per server-time slot (Packets::Divergence::SLOT_MS) this game reports what it
// has of every network vehicle and ped, its own and its copies, coarse; the server compares the copies with the
// syncer's report of the same slot. Only observes. Switch `divergence-check` (coopandreas.ini).
class CDivergenceCheck
{
public:
    // main loop, next to the sync sends
    static void Process();

private:
    static void SendReport(uint32_t slot);
    static inline uint32_t ms_nLastSlot = 0;
};
