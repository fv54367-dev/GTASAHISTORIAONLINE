#include "stdafx.h"
#include "CDivergenceCheck.h"

#include <cmath>
#include <cstdarg>
#include <cstring>

namespace
{
using namespace Packets::Divergence;

// a copy farther than this from its player may be streamed out: missing is no difference then
constexpr float NEAR_RADIUS = 50.0f;
// position: the copy trails its syncer by the interpolation delay and the slot is taken up to a frame apart
constexpr float POS_TOLERANCE = 4.0f;
constexpr float POS_TOLERANCE_PER_SPEED = 0.5f;  // seconds of travel at the syncer's speed
// health units of the entry (vehicles health / 4, peds health)
constexpr int HEALTH_TOLERANCE = 40;
// slots a difference must last before it is written
constexpr int SLOTS_TO_LOG = 2;
constexpr uint32_t SUMMARY_SLOTS = 60000 / SLOT_MS;
constexpr unsigned int MAX_LOG_LINES = 5000;

float Distance(int ax, int ay, int az, float bx, float by, float bz)
{
    const float dx = ax - bx, dy = ay - by, dz = az - bz;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

CNetworkPlayer* SyncerOf(uint64_t id, uint8_t kind)
{
    if (kind == KIND_VEHICLE)
    {
        auto pVehicle = CNetworkVehicleManager::GetVehicle(vehicleid_t::FromPacked(id));
        return pVehicle ? pVehicle->m_pSyncer : nullptr;
    }
    auto pPed = CNetworkPedManager::GetPed(pedid_t::FromPacked(id));
    return pPed ? pPed->m_pSyncer : nullptr;
}

const char* KindName(uint8_t kind)
{
    return kind == KIND_VEHICLE ? "veh" : "ped";
}
}  // namespace

void CDivergenceCheck::Log(const char* format, ...)
{
    static std::FILE* pFile = nullptr;
    static unsigned int nLines = 0;
    if (nLines >= MAX_LOG_LINES)
        return;
    if (pFile == nullptr)
    {
        std::error_code error;
        std::filesystem::create_directories("logs", error);
        pFile = std::fopen("logs/divergence.log", "a");
        if (pFile == nullptr)
            return;
    }
    char text[512];
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    std::fprintf(pFile, "t=%u %s\n", g_serverTime, text);
    std::fflush(pFile);
    nLines++;
}

void CDivergenceCheck::OnReport(DivergenceReport* pReport, CNetworkPlayer* pPlayer)
{
    if (!CConfigManager::GetConfigDivergenceCheck())
        return;

    SPlayerReports& reports = ms_reports[pPlayer->m_playerId];
    SReport& building = reports.building;
    // a new slot starts over (a part of the previous one that never ended is dropped)
    if (building.slot != pReport->slot || pReport->part == 0)
    {
        building.entries.clear();
        building.slot = pReport->slot;
    }
    for (int i = 0; i < pReport->count; i++)
    {
        const Entry& entry = pReport->entries[i];
        building.entries[Key(entry.id, entry.kind)] = entry;
    }
    if (!pReport->last)
        return;

    reports.done[1] = std::move(reports.done[0]);
    reports.done[0] = std::move(building);
    reports.done[0].bComplete = true;
    building = SReport{};

    const SReport& mine = reports.done[0];
    for (auto& [otherId, otherReports] : ms_reports)
    {
        if (otherId == pPlayer->m_playerId || CNetworkPlayerManager::GetPlayer(otherId) == nullptr)
            continue;
        if (const SReport* theirs = FindDone(otherReports, mine.slot))
            Compare(pPlayer->m_playerId, mine, otherId, *theirs);
    }

    if (mine.slot - ms_nSummarySlot >= SUMMARY_SLOTS)
    {
        if (ms_nSummarySlot != 0)
            Log("summary slots=%u compared=%u divergent-open=%u", SUMMARY_SLOTS, ms_nCompared, ms_nDivergent);
        ms_nSummarySlot = mine.slot;
        ms_nCompared = 0;
    }
}

const CDivergenceCheck::SReport* CDivergenceCheck::FindDone(const SPlayerReports& reports, uint32_t slot)
{
    for (const SReport& report : reports.done)
    {
        if (report.bComplete && report.slot == slot)
            return &report;
    }
    return nullptr;
}

void CDivergenceCheck::Compare(playerid_t a, const SReport& ra, playerid_t b, const SReport& rb)
{
    auto compareOwned = [](playerid_t owner, const SReport& ownerReport, playerid_t copy, const SReport& copyReport) {
        for (const auto& [key, ownerEntry] : ownerReport.entries)
        {
            if ((ownerEntry.flags & (FLAG_EXISTS | FLAG_SYNCING)) != (FLAG_EXISTS | FLAG_SYNCING))
                continue;
            // the server's syncer, not only what the report says (a handover between the two slots)
            CNetworkPlayer* pSyncer = SyncerOf(key.first, key.second);
            if (pSyncer == nullptr || pSyncer->m_playerId != owner)
                continue;
            auto it = copyReport.entries.find(key);
            CompareOne(key, owner, ownerEntry, copy, it != copyReport.entries.end() ? &it->second : nullptr,
                ownerReport.slot);
        }
    };
    compareOwned(a, ra, b, rb);
    compareOwned(b, rb, a, ra);
}

void CDivergenceCheck::CompareOne(
    const Key& key, playerid_t owner, const Entry& ownerEntry, playerid_t copy, const Entry* copyEntry, uint32_t slot)
{
    CNetworkPlayer* pCopyPlayer = CNetworkPlayerManager::GetPlayer(copy);
    if (pCopyPlayer == nullptr)
        return;
    ms_nCompared++;

    const float nearCopy = Distance(ownerEntry.x, ownerEntry.y, ownerEntry.z, pCopyPlayer->m_vecPos.x,
        pCopyPlayer->m_vecPos.y, pCopyPlayer->m_vecPos.z);
    const char* reason = nullptr;
    float posDiff = 0.0f;
    if (copyEntry == nullptr)
    {
        if (nearCopy < NEAR_RADIUS)
            reason = "no-record";
    }
    else if (!(copyEntry->flags & FLAG_EXISTS))
    {
        if (nearCopy < NEAR_RADIUS)
            reason = "not-created";
    }
    else
    {
        posDiff = Distance(ownerEntry.x, ownerEntry.y, ownerEntry.z, (float)copyEntry->x, (float)copyEntry->y,
            (float)copyEntry->z);
        if ((ownerEntry.flags & FLAG_DEAD) != (copyEntry->flags & FLAG_DEAD))
            reason = "dead";
        else if ((ownerEntry.flags & FLAG_IN_VEHICLE) != (copyEntry->flags & FLAG_IN_VEHICLE))
            reason = "in-vehicle";
        else if (posDiff > POS_TOLERANCE + ownerEntry.speed * POS_TOLERANCE_PER_SPEED)
            reason = "pos";
        else if (std::abs((int)ownerEntry.health - (int)copyEntry->health) > HEALTH_TOLERANCE)
            reason = "health";
    }

    const auto streakKey = std::make_pair(key, copy.value());
    auto it = ms_streaks.find(streakKey);
    if (reason == nullptr)
    {
        if (it != ms_streaks.end())
        {
            if (it->second.bLogged)
            {
                Log("divergence-end %s c%uv%u owner=p%u copy=p%u reason=%s first-slot=%u last-slot=%u slots=%d",
                    KindName(key.second), (uint32_t)(key.first >> 32), (uint32_t)key.first, owner.value(),
                    copy.value(), it->second.reason, it->second.firstSlot, it->second.lastSlot, it->second.slots);
                if (ms_nDivergent > 0)
                    ms_nDivergent--;
            }
            ms_streaks.erase(it);
        }
        return;
    }

    if (it == ms_streaks.end() || it->second.lastSlot + 1 != slot || strcmp(it->second.reason, reason) != 0)
    {
        if (it != ms_streaks.end() && it->second.bLogged && ms_nDivergent > 0)
            ms_nDivergent--;
        SStreak fresh{};
        fresh.firstSlot = slot;
        fresh.reason = reason;
        it = ms_streaks.insert_or_assign(streakKey, fresh).first;
    }
    SStreak& streak = it->second;
    streak.lastSlot = slot;
    streak.slots++;
    if (!streak.bLogged && streak.slots >= SLOTS_TO_LOG)
    {
        streak.bLogged = true;
        ms_nDivergent++;
        // both entries in full: the first slot where they parted and what each game had
        Log("divergence-start %s c%uv%u owner=p%u copy=p%u reason=%s first-slot=%u pos-diff=%.1f copy-player-dist=%.1f "
            "owner[flags=%u pos=%d,%d,%d health=%u speed=%u] copy[%s flags=%u pos=%d,%d,%d health=%u speed=%u]",
            KindName(key.second), (uint32_t)(key.first >> 32), (uint32_t)key.first, owner.value(), copy.value(), reason,
            streak.firstSlot, posDiff, nearCopy, ownerEntry.flags, ownerEntry.x, ownerEntry.y, ownerEntry.z,
            ownerEntry.health, ownerEntry.speed, copyEntry ? "record" : "none", copyEntry ? copyEntry->flags : 0,
            copyEntry ? copyEntry->x : 0, copyEntry ? copyEntry->y : 0, copyEntry ? copyEntry->z : 0,
            copyEntry ? copyEntry->health : 0, copyEntry ? copyEntry->speed : 0);
    }
}

void CDivergenceCheck::ForgetPlayer(CNetworkPlayer* pPlayer)
{
    ms_reports.erase(pPlayer->m_playerId);
    for (auto it = ms_streaks.begin(); it != ms_streaks.end();)
    {
        if (it->first.second == pPlayer->m_playerId.value())
        {
            if (it->second.bLogged && ms_nDivergent > 0)
                ms_nDivergent--;
            it = ms_streaks.erase(it);
        }
        else
            ++it;
    }
}

PACKET_HANDLER(ePacketType::DIVERGENCE_REPORT, Packets::Divergence::DivergenceReport* pReport, CNetworkPlayer* pPlayer)
{
    CDivergenceCheck::OnReport(pReport, pPlayer);
}
