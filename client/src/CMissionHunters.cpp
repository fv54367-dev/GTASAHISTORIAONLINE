#include "stdafx.h"
#include "CMissionHunters.h"
#include "CCoopMission.h"
#include "CMissionMirror.h"
#include "CConfigLoader.h"
#include "CTaskComplexKillPedOnFoot.h"

static constexpr float MAX_SWITCH_DISTANCE = 40.0f;
static constexpr float SWITCH_RATIO = 0.7f;

static bool IsHuntable(CPed* ped, unsigned char areaCode)
{
    return ped && ped->m_fHealth > 0.0f && ped->m_nAreaCode == areaCode;
}

// the player ped this ped is hunting: the local one or a network player's
static bool IsPlayerPed(CPed* ped)
{
    if (!ped)
        return false;
    if (ped == FindPlayerPed(0))
        return true;
    return CNetworkPlayerManager::GetPlayer(ped) != nullptr;
}

void CMissionHunters::Process()
{
    if (!CConfigLoader::ms_bMissionHunters || CCoopMission::IsLocalIndividualMission() || CCoopMission::HasLocalLeft())
        return;

    CPlayerPed* localPlayer = FindPlayerPed(0);
    if (!localPlayer)
        return;

    for (CNetworkPed* networkPed : CNetworkPedManager::m_pPeds)
    {
        CPed* ped = networkPed->m_pPed;
        if (!networkPed->m_bSyncing || !ped || ped->m_nCreatedBy != 2 || ped->m_fHealth <= 0.0f || !ped->m_pIntelligence)
            continue;

        auto* task = static_cast<CTaskComplexKillPedOnFoot*>(
            ped->m_pIntelligence->m_TaskMgr.FindActiveTaskByType(TASK_COMPLEX_KILL_PED_ON_FOOT));
        if (!task || !IsPlayerPed(task->m_pTarget))
            continue;

        const CVector& pos = ped->GetPosition();
        CPed* target = task->m_pTarget;
        const float targetDistance = (target->GetPosition() - pos).Magnitude();

        // nearest player of the mission, the local one included
        CPed* best = IsHuntable(localPlayer, ped->m_nAreaCode) ? localPlayer : nullptr;
        float bestDistance = best ? (localPlayer->GetPosition() - pos).Magnitude() : FLT_MAX;
        for (CNetworkPlayer* networkPlayer : CNetworkPlayerManager::m_pPlayers)
        {
            if (!IsHuntable(networkPlayer->m_pPed, ped->m_nAreaCode) || !CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
                continue;
            const float distance = (networkPlayer->m_pPed->GetPosition() - pos).Magnitude();
            if (distance < bestDistance)
            {
                best = networkPlayer->m_pPed;
                bestDistance = distance;
            }
        }

        if (!best || best == target || bestDistance > MAX_SWITCH_DISTANCE || bestDistance > targetDistance * SWITCH_RATIO)
            continue;

        Command<Commands::TASK_KILL_CHAR_ON_FOOT>(CPools::GetPedRef(ped), CPools::GetPedRef(best));
        CMissionMirror::LogEventf("hunter-retarget model=%d from=%.1f to=%.1f", ped->m_nModelIndex, targetDistance, bestDistance);
    }
}
