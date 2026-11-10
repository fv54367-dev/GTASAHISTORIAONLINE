#include "stdafx.h"
#include "CPedDamageSync.h"
#include "CNetworkPed.h"
#include "CMissionMirror.h"
#include <Fx_c.h>

// gta-reversed EventDamage.h: fields of CEventDamage after CEventEditableResponse (0x14 bytes)
static constexpr size_t EVENT_DAMAGE_WEAPON_TYPE = 0x1C;
static constexpr size_t EVENT_DAMAGE_PED_PIECE = 0x20;
static constexpr size_t EVENT_DAMAGE_DIRECTION = 0x24;

// eWeaponType: 0..46 are the weapons a ped can hold (47+ are vehicles, explosions, falls, drowning...)
static constexpr int LAST_HELD_WEAPON = 46;

struct SPendingNpcDamage
{
    pedid_t pedid{};
    float fBefore = 0.0f;
    eWeaponType weaponType = WEAPON_UNARMED;
    uint8_t pedPiece = 0;
    uint8_t direction = 0;
};

struct SPendingPlayerHit
{
    pedid_t pedid{};
    playerid_t playerid{};
    float fBefore = 0.0f;
    eWeaponType weaponType = WEAPON_UNARMED;
    uint8_t pedPiece = 0;
    uint8_t direction = 0;
};

static std::vector<SPendingNpcDamage> s_aPendingNpcDamage;
static std::vector<SPendingPlayerHit> s_aPendingPlayerHits;
// inside ApplyAuthoritativeDamage: the damage comes from the authority, it is neither discarded nor reported again
static bool s_bApplying = false;

// gta-reversed Event.h: GetSourceEntity is vtable slot 10 (for a vehicle CEventDamage gives its driver)
static CEntity* GetEventSource(void* event)
{
    auto** vtable = *reinterpret_cast<void***>(event);
    return reinterpret_cast<CEntity*(__thiscall*)(void*)>(vtable[10])(event);
}

static eWeaponType GetEventWeapon(void* event)
{
    return *reinterpret_cast<eWeaponType*>(reinterpret_cast<char*>(event) + EVENT_DAMAGE_WEAPON_TYPE);
}

static uint8_t GetEventPedPiece(void* event)
{
    const int piece = *reinterpret_cast<int*>(reinterpret_cast<char*>(event) + EVENT_DAMAGE_PED_PIECE);
    return static_cast<uint8_t>(std::clamp(piece, 0, 15));
}

static uint8_t GetEventDirection(void* event)
{
    const uint8_t direction = *reinterpret_cast<uint8_t*>(reinterpret_cast<char*>(event) + EVENT_DAMAGE_DIRECTION);
    return std::min<uint8_t>(direction, 7);
}

static float GetTotalHealth(CPed* ped)
{
    return std::max(ped->m_fHealth, 0.0f) + std::max(ped->m_fArmour, 0.0f);
}

// explosions, fire and projectiles travel on their own packets and the syncer simulates them itself
static bool IsAreaWeapon(int weaponType)
{
    switch (weaponType)
    {
    case 16:  // grenade
    case 17:  // tear gas
    case 18:  // molotov
    case 35:  // rocket launcher
    case 36:  // heat seeking rocket launcher
    case 37:  // flamethrower
    case 39:  // satchel charge
    case 51:  // explosion
        return true;
    }
    return false;
}

// damage the local player does himself: his weapons, his fists, the vehicle he drives
static bool IsLocalPlayerDamage(CEntity* source, int weaponType)
{
    CPed* localPlayer = FindPlayerPed(0);
    if (source == nullptr || localPlayer == nullptr || IsAreaWeapon(weaponType))
        return false;

    if (source == localPlayer)
        return true;

    return source->m_nType == ENTITY_TYPE_VEHICLE && static_cast<CVehicle*>(source)->m_pDriver == localPlayer;
}

bool CPedDamageSync::IsEnabled()
{
    return CConfigLoader::ms_bPedDamageAuthority && CNetwork::m_bAuthenticated;
}

bool CPedDamageSync::ShouldDiscard(void* event, CPed* ped)
{
    if (event == nullptr || ped == nullptr || s_bApplying || !IsEnabled())
        return false;

    CEntity* source = GetEventSource(event);
    const int weaponType = GetEventWeapon(event);

    if (ped->IsPlayer())
    {
        // the copies of the NPCs of other players do not hurt us by themselves: their syncer reports the hits
        if (ped != FindPlayerPed(0) || source == nullptr || source->m_nType != ENTITY_TYPE_PED ||
            weaponType > LAST_HELD_WEAPON)
            return false;

        CNetworkPed* networkPed = CNetworkPedManager::GetPed(source);
        return networkPed != nullptr && !networkPed->m_bSyncing;
    }

    CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
    if (networkPed == nullptr)
        return false;

    // the shooter reports his own damage: the replay of his shot hurts no NPC, ours or a copy
    if (ms_bReplayingRemoteShot)
        return true;

    if (networkPed->m_bSyncing)
        return false;

    // a copy only takes the damage of the local player; the rest is decided by its syncer
    return !IsLocalPlayerDamage(source, weaponType);
}

void CPedDamageSync::OnAccepted(void* event, CPed* ped)
{
    if (event == nullptr || ped == nullptr || s_bApplying || !IsEnabled())
        return;

    CEntity* source = GetEventSource(event);
    const eWeaponType weaponType = GetEventWeapon(event);

    if (ped->IsPlayer())
    {
        // one of our NPCs hurt another player: measured on his copy here and sent to him (PED_HIT_PLAYER)
        CNetworkPlayer* target = CNetworkPlayerManager::GetPlayer(ped);
        if (target == nullptr || source == nullptr || source->m_nType != ENTITY_TYPE_PED ||
            weaponType > LAST_HELD_WEAPON)
            return;

        CNetworkPed* networkPed = CNetworkPedManager::GetPed(source);
        if (networkPed == nullptr || !networkPed->m_bSyncing)
            return;

        // AffectsPed runs several times per event: the first one of the frame has the health before the damage
        for (const SPendingPlayerHit& pending : s_aPendingPlayerHits)
            if (pending.pedid == networkPed->m_pedId && pending.playerid == target->m_playerId)
                return;

        SPendingPlayerHit pending{};
        pending.pedid = networkPed->m_pedId;
        pending.playerid = target->m_playerId;
        pending.fBefore = GetTotalHealth(ped);
        pending.weaponType = weaponType;
        pending.pedPiece = GetEventPedPiece(event);
        pending.direction = GetEventDirection(event);
        s_aPendingPlayerHits.push_back(pending);
        return;
    }

    CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
    if (networkPed == nullptr || networkPed->m_bSyncing || ped->m_fHealth < 1.0f ||
        !IsLocalPlayerDamage(source, weaponType))
        return;

    networkPed->m_nLocalDamageUntil = (CConfigLoader::GetSyncTime() + LOCAL_DAMAGE_WINDOW) | 1;

    for (const SPendingNpcDamage& pending : s_aPendingNpcDamage)
        if (pending.pedid == networkPed->m_pedId)
            return;

    SPendingNpcDamage pending{};
    pending.pedid = networkPed->m_pedId;
    pending.fBefore = GetTotalHealth(ped);
    pending.weaponType = weaponType;
    pending.pedPiece = GetEventPedPiece(event);
    pending.direction = GetEventDirection(event);
    s_aPendingNpcDamage.push_back(pending);
}

void CPedDamageSync::Flush()
{
    if (s_aPendingNpcDamage.empty() && s_aPendingPlayerHits.empty())
        return;

    static int nLogged = 0;

    if (IsEnabled())
    {
        for (const SPendingNpcDamage& pending : s_aPendingNpcDamage)
        {
            CNetworkPed* networkPed = CNetworkPedManager::GetPed(pending.pedid);
            if (networkPed == nullptr || networkPed->m_bSyncing || networkPed->m_bStreamedOut)
                continue;

            CPed* ped = networkPed->m_pPed;
            if (ped == nullptr || !ped->IsVTableValid())
                continue;

            const bool bKilled = !ped->IsAlive() || ped->m_fHealth < 1.0f;
            const float fLoss = pending.fBefore - GetTotalHealth(ped);
            if (fLoss < 0.5f && !bKilled)
                continue;

            Packets::Peds::PedDamage packet{};
            packet.pedid = pending.pedid;
            packet.weaponType = pending.weaponType;
            packet.pedPiece = pending.pedPiece;
            packet.direction = pending.direction;
            packet.loss = static_cast<uint16_t>(std::clamp(static_cast<int>(std::ceil(std::max(fLoss, 0.0f))), 0, 5000));
            packet.killed = bKilled;
            GetPacketFactory().Send(packet);

            if (nLogged < 60)
            {
                nLogged++;
                CMissionMirror::LogEventf("ped-damage-report model=%d weapon=%d loss=%d killed=%d", ped->m_nModelIndex,
                    (int)pending.weaponType, (int)packet.loss, (int)bKilled);
            }
        }

        for (const SPendingPlayerHit& pending : s_aPendingPlayerHits)
        {
            CNetworkPlayer* target = CNetworkPlayerManager::GetPlayer(pending.playerid);
            if (target == nullptr || target->m_pPed == nullptr || !target->m_pPed->IsVTableValid())
                continue;

            const float fLoss = pending.fBefore - GetTotalHealth(target->m_pPed);
            if (fLoss < 0.5f)
                continue;

            Packets::Peds::PedHitPlayer packet{};
            packet.pedid = pending.pedid;
            packet.playerid = pending.playerid;
            packet.weaponType = pending.weaponType;
            packet.pedPiece = pending.pedPiece;
            packet.direction = pending.direction;
            packet.loss = static_cast<uint16_t>(std::clamp(static_cast<int>(std::ceil(fLoss)), 1, 5000));
            GetPacketFactory().Send(packet);

            if (nLogged < 60)
            {
                nLogged++;
                CMissionMirror::LogEventf("ped-hit-player-report weapon=%d loss=%d", (int)pending.weaponType,
                    (int)packet.loss);
            }
        }
    }

    s_aPendingNpcDamage.clear();
    s_aPendingPlayerHits.clear();
}

// The damage goes through the game's own path (CWeapon::GenerateDamageEvent 0x73A530, gta-reversed Weapon.cpp:158:
// AffectsPed, damage response, reaction, death) and is then lowered to the exact value the other side measured.
// Never heals. An invulnerable ped, a protected ally or a cutscene refuse it like any other damage.
static void ApplyAuthoritativeDamage(CPed* victim, CEntity* attacker, eWeaponType weaponType, uint8_t pedPiece,
    uint8_t direction, float fLoss, bool bKill)
{
    const float fBefore = GetTotalHealth(victim);
    const float fExpected = fBefore - fLoss;
    const int nDamage = (bKill || fExpected < 1.0f) ? 5000 : std::max(1, static_cast<int>(std::ceil(fLoss)));

    s_bApplying = true;
    CWeapon::GenerateDamageEvent(victim, attacker, weaponType, nDamage, static_cast<ePedPieceTypes>(pedPiece), direction);
    s_bApplying = false;

    if (!victim->IsAlive() || fExpected < 1.0f)
        return;

    const float fAfter = GetTotalHealth(victim);
    if (fAfter >= fBefore || fAfter <= fExpected)
        return;

    const float fExtra = fAfter - fExpected;
    const float fFromArmour = std::min(std::max(victim->m_fArmour, 0.0f), fExtra);
    victim->m_fArmour -= fFromArmour;
    victim->m_fHealth = std::max(1.0f, victim->m_fHealth - (fExtra - fFromArmour));
}

void CPedDamageSync::HandleDamage(Packets::Peds::PedDamage& packet)
{
    if (!IsEnabled())
        return;

    // only the syncer applies it (the server sends it to the current one; a change in flight is dropped here)
    CNetworkPed* networkPed = CNetworkPedManager::GetPed(packet.pedid);
    if (networkPed == nullptr || !networkPed->m_bSyncing)
        return;

    CPed* ped = networkPed->m_pPed;
    if (!IsPedPointerValid(ped) || !ped->IsAlive())
        return;

    CNetworkPlayer* attacker = CNetworkPlayerManager::GetPlayer(packet.attackerId);
    CEntity* attackerPed = attacker != nullptr && attacker->m_pPed != nullptr && attacker->m_pPed->IsVTableValid()
                               ? attacker->m_pPed
                               : nullptr;

    // the health travels in one byte: the copy of a ped with more than 255 can die long before the real one
    const bool bKill = packet.killed && ped->m_fHealth <= 255.0f;
    const float fBefore = GetTotalHealth(ped);
    const int nModel = ped->m_nModelIndex;
    ApplyAuthoritativeDamage(ped, attackerPed, packet.weaponType, packet.pedPiece, packet.direction, packet.loss, bKill);

    static int nLogged = 0;
    if (nLogged < 60)
    {
        nLogged++;
        const bool bValid = IsPedPointerValid(ped);
        CMissionMirror::LogEventf("ped-damage-apply model=%d weapon=%d loss=%d killed=%d before=%.0f after=%.0f alive=%d",
            nModel, (int)packet.weaponType, (int)packet.loss, (int)packet.killed, fBefore,
            bValid ? GetTotalHealth(ped) : 0.0f, bValid ? (int)ped->IsAlive() : 0);
    }
}

void CPedDamageSync::HandleHitPlayer(Packets::Peds::PedHitPlayer& packet)
{
    if (!IsEnabled() || !(packet.playerid == CNetworkPlayerManager::m_localPlayerId))
        return;

    CPed* localPlayer = FindPlayerPed(0);
    if (localPlayer == nullptr || !localPlayer->IsAlive())
        return;

    // the copy of the NPC is the author when we have it; streamed out, the damage has no author
    CNetworkPed* networkPed = CNetworkPedManager::GetPed(packet.pedid);
    CEntity* shooter = networkPed != nullptr && !networkPed->m_bSyncing && !networkPed->m_bStreamedOut &&
                               networkPed->m_pPed != nullptr && networkPed->m_pPed->IsVTableValid()
                           ? networkPed->m_pPed
                           : nullptr;

    const float fBefore = GetTotalHealth(localPlayer);
    ApplyAuthoritativeDamage(localPlayer, shooter, packet.weaponType, packet.pedPiece, packet.direction, packet.loss,
        false);

    static int nLogged = 0;
    if (nLogged < 60)
    {
        nLogged++;
        CMissionMirror::LogEventf("ped-hit-player-apply weapon=%d loss=%d before=%.0f after=%.0f", (int)packet.weaponType,
            (int)packet.loss, fBefore, GetTotalHealth(localPlayer));
    }
}

// A copy the local player killed whose syncer did not kill it (protected ally, invulnerable, more health than the
// byte carries) would stay on the floor here and alive there. Once the answer window is over it is built again from
// the record, standing and with the last task state of its syncer.
void CPedDamageSync::ProcessCopy(CNetworkPed* networkPed)
{
    if (networkPed == nullptr || networkPed->m_bSyncing || networkPed->m_bStreamedOut)
        return;

    CPed* ped = networkPed->m_pPed;
    if (ped == nullptr || !IsEnabled() || ped->IsAlive() || networkPed->m_fHealth < 1.0f ||
        ped->m_nPedFlags.bInVehicle)
    {
        networkPed->m_nDeadMismatchSince = 0;
        return;
    }

    const uint32_t now = CConfigLoader::GetSyncTime();
    if (networkPed->m_nLocalDamageUntil != 0 && (int32_t)(networkPed->m_nLocalDamageUntil - now) > 0)
        return;

    if (networkPed->m_nDeadMismatchSince == 0)
    {
        networkPed->m_nDeadMismatchSince = now | 1;
        return;
    }

    if ((int32_t)(now - networkPed->m_nDeadMismatchSince) < (int32_t)DEAD_MISMATCH_TIME)
        return;

    networkPed->m_nDeadMismatchSince = 0;
    networkPed->m_nLocalDamageUntil = 0;

    static int nLogged = 0;
    if (nLogged < 60)
    {
        nLogged++;
        CMissionMirror::LogEventf("ped-copy-revive model=%d health=%.0f", ped->m_nModelIndex, networkPed->m_fHealth);
    }

    // StreamOut keeps the health of the game ped (the dead copy): the one of the syncer is the one that counts
    const float fHealth = networkPed->m_fHealth;
    networkPed->StreamOut();
    networkPed->m_fHealth = fHealth;
    if (networkPed->StreamIn())
        networkPed->ApplySavedTaskState();
}

// DoBulletImpact only adds the blood when its own damage event was accepted (gta-reversed Weapon.cpp:723): the
// replay of another player's shot on an NPC is discarded, so the blood is added here.
void CPedDamageSync::AddReplayBlood(CEntity* victim, CColPoint& colPoint, int incrementalHit)
{
    if (!IsEnabled() || victim == nullptr || incrementalHit > 0 || victim->m_nType != ENTITY_TYPE_PED)
        return;

    CPed* ped = static_cast<CPed*>(victim);
    if (!IsPedPointerValid(ped) || ped->IsPlayer() || CNetworkPedManager::GetPed(ped) == nullptr)
        return;

    g_fx.AddBlood(colPoint.m_vecPoint, colPoint.m_vecNormal, 8, ped->m_fContactSurfaceBrightness);
}
