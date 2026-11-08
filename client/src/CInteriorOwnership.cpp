#include "stdafx.h"
#include "CInteriorOwnership.h"
#include <COpCodeSync.h>
#include <CCoopMission.h>
#include <CMissionMode.h>
#include <CMissionMirror.h>

CInteriorOwnership::Role CInteriorOwnership::s_role = CInteriorOwnership::Role::None;
playerid_t CInteriorOwnership::s_ownerId;
unsigned char CInteriorOwnership::s_nAreaCode = 0;
bool CInteriorOwnership::s_bOwnerUnconfirmed = false;
unsigned int CInteriorOwnership::s_nOwnerMissingTicks = 0;
uint32_t CInteriorOwnership::s_nHandoverGraceUntil = 0;
bool CInteriorOwnership::s_bGotTakeover = false;
std::list<CPed*> CInteriorOwnership::s_hiddenPeds;

static bool IsValidPed(CPed* ped)
{
    return ped && IsPedPointerValid(ped) && ped->IsVTableValid() && ped->m_matrix;
}

// A vanilla guest has no local mission script; use the authority and participation state.
static bool IsAuthorityMissionPed(const CNetworkPed* networkPed)
{
    if (!CConfigLoader::ms_bMissionInteriorSafety || !CNetwork::m_bConnected || !networkPed ||
        networkPed->m_nCreatedBy != MISSION_CHAR || networkPed->m_bSyncing ||
        CCoopMission::IsScriptAuthority() || CMissionMode::IsIndividual() || CCoopMission::HasLocalLeft() ||
        COpCodeSync::IsLocalMissionRunning() ||
        (CCoopMission::IsActive() && !CCoopMission::IsLocalParticipant()) ||
        !CTheScripts::OnAMissionFlag || !CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag])
        return false;

    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer || localPlayer->m_fHealth <= 0.0f ||
        CWorld::Players[0].m_nPlayerState == PLAYERSTATE_HASDIED ||
        CWorld::Players[0].m_nPlayerState == PLAYERSTATE_HASBEENARRESTED)
        return false;

    for (auto player : CNetworkPlayerManager::m_pPlayers)
    {
        const bool authority = CCoopMission::IsRunning() ? player->m_playerId == CCoopMission::GetOwnerId()
                                                       : player->m_bIsHost;
        if (authority && player->m_pPed && player->m_nRunningMission >= 0 &&
            CCoopMission::ShouldIncludeNetworkPlayer(player) &&
            networkPed->m_pedId.creator() == player->m_playerId)
            return true;
    }
    return false;
}

// mission peds of a coop mission are shared, and the ones of an individual mission are local to that player
static bool IsMissionPed(CPed* ped)
{
    if (ped->m_nCreatedBy != MISSION_CHAR)
        return false;

    return COpCodeSync::IsSyncedMissionRunning() || COpCodeSync::IsLocalOnlyMissionRunning() ||
           IsAuthorityMissionPed(CNetworkPedManager::GetPed(ped));
}

static bool IsInLocalInterior(CPed* ped, const CPlayerPed* localPlayer)
{
    if (!localPlayer || localPlayer->m_nAreaCode == 0)
        return false;

    if (ped->m_nAreaCode != 0)
        return ped->m_nAreaCode == localPlayer->m_nAreaCode;

    return DistanceBetweenPoints(ped->GetPosition(), localPlayer->GetPosition()) < CInteriorOwnership::SAME_INTERIOR_RADIUS;
}

// a network player (not us) inside the given interior
static bool IsPlayerInInterior(const CNetworkPlayer* networkPlayer, const CPlayerPed* localPlayer, unsigned char areaCode)
{
    CPlayerPed* ped = networkPlayer ? networkPlayer->m_pPed : nullptr;
    if (!ped || ped == localPlayer || !ped->m_matrix)
        return false;

    if (DistanceBetweenPoints(ped->GetPosition(), localPlayer->GetPosition()) >= CInteriorOwnership::SAME_INTERIOR_RADIUS)
        return false;

    // a remote copy whose area is still unknown is taken as inside when it is this close (the main map is far away)
    return ped->m_nAreaCode != 0 ? ped->m_nAreaCode == areaCode : true;
}

static playerid_t FindLowestOtherPlayer(const CPlayerPed* localPlayer, unsigned char areaCode)
{
    playerid_t lowest;

    for (CNetworkPlayer* networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (!IsPlayerInInterior(networkPlayer, localPlayer, areaCode))
            continue;

        if (!lowest.valid() || networkPlayer->m_playerId < lowest)
            lowest = networkPlayer->m_playerId;
    }

    return lowest;
}

// used when the owner leaves: the lowest player id among the ones still inside becomes the owner
static uint32_t FindLowestPlayerIncludingLocal(const CPlayerPed* localPlayer, unsigned char areaCode)
{
    uint32_t lowest = CNetworkPlayerManager::m_localPlayerId.valid() ? CNetworkPlayerManager::m_localPlayerId.value()
                                                                   : 0xFFFFFFFFu;

    for (CNetworkPlayer* networkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (IsPlayerInInterior(networkPlayer, localPlayer, areaCode) && networkPlayer->m_playerId.value() < lowest)
            lowest = networkPlayer->m_playerId.value();
    }

    return lowest;
}

static bool IsPlayerInInterior(playerid_t playerid, const CPlayerPed* localPlayer, unsigned char areaCode)
{
    return IsPlayerInInterior(CNetworkPlayerManager::GetPlayer(playerid), localPlayer, areaCode);
}

void CInteriorOwnership::RestoreHiddenPeds(bool alsoSync)
{
    for (auto it = s_hiddenPeds.begin(); it != s_hiddenPeds.end();)
    {
        CPed* ped = *it;
        if (ped)
        {
            if (ped->IsVTableValid())
            {
                ped->m_bIsVisible = true;
                ped->m_bUsesCollision = true;

                if (alsoSync && ped->m_matrix && s_nAreaCode != 0 && ped->m_nPedType > 1 && !IsMissionPed(ped) &&
                    !CNetworkPedManager::GetPed(ped))
                {
                    CNetworkPed::CreateHosted(ped);
                }
            }

            ped->CleanUpOldReference((CEntity**)&*it);
        }
        it = s_hiddenPeds.erase(it);
    }
    s_hiddenPeds.clear();
}

void CInteriorOwnership::HideLocalInteriorPeds()
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer)
        return;

    for (CPed* ped : CPools::ms_pPedPool)
    {
        if (ShouldHideLocalPed(ped))
            HideLocalPed(ped);
    }
}

void CInteriorOwnership::BecomeOwner(bool unconfirmed)
{
    s_role = Role::Owner;
    s_ownerId = CNetworkPlayerManager::m_localPlayerId;
    s_bOwnerUnconfirmed = unconfirmed;
    s_nOwnerMissingTicks = 0;
    s_bGotTakeover = false;  // F bug 11: a takeover of a previous ownership must not skip the handover grace

    // D interior-handover: when the previous owner leaves, his peds are released (B2) and the take-overs arrive a
    // couple of ticks later; showing (and hosting) our own local population right away would flash a different one.
    // A take-over that already arrived while we were still his guest needs no extra wait.
    if (!unconfirmed && CConfigLoader::ms_bInteriorHandover)
    {
        if (!s_bGotTakeover)
            s_nHandoverGraceUntil = CConfigLoader::GetSyncTime() + INTERIOR_HANDOVER_GRACE;
        return;
    }

    RestoreHiddenPeds(s_nAreaCode != 0);
}

// D interior-handover: a ped of our interior was handed over to us; while the grace period runs, this keeps our own
// hidden population hidden (LeaveInterior shows it again when we finally leave)
void CInteriorOwnership::OnPedTakeover(unsigned char areaCode)
{
    if (s_nAreaCode == 0)
        return;

    // an unknown area (the record never learned it) is accepted: interiors are far away from the main map
    if (areaCode != 0 && areaCode != s_nAreaCode)
        return;

    s_bGotTakeover = true;
}

void CInteriorOwnership::BecomeGuest(playerid_t ownerId)
{
    bool wasGuest = s_role == Role::Guest;

    s_role = Role::Guest;
    s_ownerId = ownerId;
    s_bOwnerUnconfirmed = false;
    s_nOwnerMissingTicks = 0;
    s_nHandoverGraceUntil = 0;
    s_bGotTakeover = false;

    if (!wasGuest)
        HideLocalInteriorPeds();
}

void CInteriorOwnership::LeaveInterior()
{
    RestoreHiddenPeds(false);

    s_role = Role::None;
    s_ownerId = playerid_t();
    s_bOwnerUnconfirmed = false;
    s_nOwnerMissingTicks = 0;
    s_nHandoverGraceUntil = 0;
    s_bGotTakeover = false;
}

void CInteriorOwnership::Reset()
{
    LeaveInterior();
    s_nAreaCode = 0;
}

void CInteriorOwnership::Process()
{
    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer)
        return;

    unsigned char areaCode = localPlayer->m_nAreaCode;

    if (areaCode == 0)
    {
        if (s_role != Role::None || s_nAreaCode != 0)
            LeaveInterior();
        s_nAreaCode = 0;
        return;
    }

    // changed interior without going through the main map: the hidden peds belong to the previous one
    if (s_nAreaCode != 0 && s_nAreaCode != areaCode)
        LeaveInterior();

    bool entered = s_nAreaCode != areaCode;
    s_nAreaCode = areaCode;

    if (entered)
    {
        // the first player inside owns it: if somebody was already there, we are his guest
        playerid_t owner = FindLowestOtherPlayer(localPlayer, areaCode);
        if (owner.valid())
            BecomeGuest(owner);
        else
            BecomeOwner(true);
        return;
    }

    if (s_role == Role::Owner)
    {
        // D interior-handover: wait out the grace period before showing (and hosting) our own hidden population:
        // the peds of the owner that left are handed over to us during it
        if (s_nHandoverGraceUntil != 0)
        {
            if ((int32_t)(CConfigLoader::GetSyncTime() - s_nHandoverGraceUntil) < 0)
                return;

            s_nHandoverGraceUntil = 0;

            // at least one take-over arrived: the peds of the previous owner are ours, keep ours hidden
            if (!s_bGotTakeover)
                RestoreHiddenPeds(s_nAreaCode != 0);
            return;
        }

        if (!s_bOwnerUnconfirmed)
            return;

        // two players entered in the same interval and neither saw the other inside: the lowest player id owns
        playerid_t other = FindLowestOtherPlayer(localPlayer, areaCode);
        if (other.valid() && CNetworkPlayerManager::m_localPlayerId.valid() &&
            other.value() < CNetworkPlayerManager::m_localPlayerId.value())
        {
            BecomeGuest(other);
            return;
        }

        s_bOwnerUnconfirmed = false;
        return;
    }

    if (s_role != Role::Guest)
        return;

    // the owner left the interior or disconnected while we are still inside: the lowest id still inside owns it
    if (s_ownerId.valid() && IsPlayerInInterior(s_ownerId, localPlayer, areaCode))
    {
        s_nOwnerMissingTicks = 0;
        return;
    }

    // one missing packet is not enough: give the owner a full interval before taking the interior from him
    if (++s_nOwnerMissingTicks < 2)
        return;

    s_nOwnerMissingTicks = 0;

    uint32_t lowest = FindLowestPlayerIncludingLocal(localPlayer, areaCode);
    if (CNetworkPlayerManager::m_localPlayerId.valid() && lowest == CNetworkPlayerManager::m_localPlayerId.value())
        BecomeOwner(false);
    else if (lowest != 0xFFFFFFFFu)
        BecomeGuest(playerid_t(lowest));
}

bool CInteriorOwnership::ShouldHideLocalPed(CPed* ped)
{
    if (s_role != Role::Guest || !IsValidPed(ped))
        return false;

    // never touch players (local or remote network players)
    if (ped->IsPlayer() || ped->m_nPedType <= PED_TYPE_PLAYER_UNUSED || CNetworkPlayerManager::GetPlayer(ped))
        return false;

    // the peds of the owner are remote records: they are shown normally
    CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
    if (networkPed && !networkPed->m_bSyncing)
        return false;

    // mission peds are shared (coop) or stay local to their player (individual mission)
    if (IsMissionPed(ped))
        return false;

    return IsInLocalInterior(ped, FindPlayerPed(0));
}

void CInteriorOwnership::HideLocalPed(CPed* ped)
{
    if (!IsValidPed(ped))
        return;

    CNetworkPed* networkPed = CNetworkPedManager::GetPed(ped);
    if (networkPed)
    {
        // a remote ped: not ours, leave it alone
        if (!networkPed->m_bSyncing)
            return;

        // we were hosting it: tell the others to remove their copy, the game ped stays here (hidden)
        CNetworkPedManager::Remove(networkPed);
        delete networkPed;
    }

    ped->m_bIsVisible = false;
    ped->m_bUsesCollision = false;

    for (CPed* hiddenPed : s_hiddenPeds)
    {
        if (hiddenPed == ped)
            return;
    }

    s_hiddenPeds.push_back(ped);
    ped->RegisterReference((CEntity**)&s_hiddenPeds.back());
}

bool CInteriorOwnership::ShouldSuppressRemotePed(const CNetworkPed* networkPed)
{
    if (s_role != Role::Owner || s_nAreaCode == 0 || !networkPed || networkPed->m_bSyncing)
        return false;

    CPed* ped = networkPed->m_pPed;
    if (ped && (!ped->IsVTableValid() || ped->IsPlayer()))
        return false;

    if (IsAuthorityMissionPed(networkPed))
    {
        static uint32_t lastLog = 0;
        const uint32_t now = CConfigLoader::GetSyncTime();
        if (lastLog == 0 || now - lastLog >= 5000)
        {
            CMissionMirror::LogEventf("interior-mission-ped-keep area=%u suppressed=%d",
                s_nAreaCode, networkPed->m_bSuppressedDuplicate);
            lastLog = now;
        }
        // CStreamingSync clears suppression and streams mission records back in.
        return false;
    }

    // coop mission peds are shared by every client
    if (networkPed->m_nCreatedBy == MISSION_CHAR && COpCodeSync::IsSyncedMissionRunning())
        return false;

    if (networkPed->m_pedId.creator() == CNetworkPlayerManager::m_localPlayerId)
        return false;

    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer)
        return false;

    unsigned char pedArea = networkPed->m_nAreaCode;
    CVector pos = networkPed->m_vecLastPos;
    if (ped && ped->IsVTableValid() && ped->m_matrix)
    {
        if (ped->m_nAreaCode != 0)
            pedArea = ped->m_nAreaCode;
        pos = ped->GetPosition();
    }

    if (pedArea != 0)
        return pedArea == s_nAreaCode;

    // unknown area: interiors are far away from the main map, so this is our interior
    return DistanceBetweenPoints(pos, localPlayer->GetPosition()) < SAME_INTERIOR_RADIUS;
}
