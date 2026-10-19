#include "stdafx.h"
#include "CNetworkPed.h"
#include <CTaskSimpleCarSetPedInAsPassenger.h>
#include <CCarEnterExit.h>
#include <CTaskSimpleCarSetPedOut.h>
#include <CTaskComplexEnterCarAsPassenger.h>
#include <eAnimations.h>
#include <Hooks/PedHooks.h>

// npc-task-sync: games are 50 ms long
static const uint32_t TASK_SYNC_DURATION = 5000;
// npc-task-sync: animations are sent at most once per second
static const uint32_t TASK_SYNC_SEND_INTERVAL = 1000;

// plugin-sdk declares CAnimManager::ms_aAnimAssocGroups as an array, but 0xB4EA34 holds a pointer to it
static CAnimBlendAssocGroup* GetAnimAssocGroups()
{
    return *(CAnimBlendAssocGroup**)0xB4EA34;
}

// the game requests the animation block `index` as the streaming model 25575 + index (see CParachuteSync)
static const int ANIM_BLOCK_MODEL_BASE = 25575;

// index of the block the group plays from (-1 if the group has no block); block 0 is `ped`, always loaded
static int GetAnimBlockIndex(CAnimBlendAssocGroup& assocGroup)
{
    if (assocGroup.m_pAnimBlock == nullptr)
        return -1;

    const int index = (int)(assocGroup.m_pAnimBlock - CAnimManager::ms_aAnimBlocks);
    if (index < 0 || index >= CAnimManager::ms_numAnimBlocks)
        return -1;
    return index;
}

// the animation groups worth replicating (the rest follow from the position and the move state):
// falls / knock downs / getting up, cower, hands up, phone, sitting, cashier, idle chat, melee, swimming
static bool IsRelevantDefaultAnimation(int animId)
{
    // falls, knock downs and getting up
    if (animId >= ANIM_DEFAULT_KO_SHOT_FRONT_0 && animId <= ANIM_DEFAULT_KO_SPIN_L)
        return true;
    if (animId == ANIM_DEFAULT_FLOOR_HIT || animId == ANIM_DEFAULT_FLOOR_HIT_F)
        return true;
    if (animId >= ANIM_DEFAULT_GETUP_0 && animId <= ANIM_DEFAULT_GETUP_FRONT)
        return true;

    // cower and hands up
    if (animId >= ANIM_DEFAULT_DUCK_COWER && animId <= ANIM_DEFAULT_HANDSCOWER)
        return true;

    // phone
    if (animId >= ANIM_DEFAULT_PHONE_IN && animId <= ANIM_DEFAULT_PHONE_TALK)
        return true;

    // sitting and the ATM (the cashier itself is in the int_shop group)
    if (animId >= ANIM_DEFAULT_SEAT_DOWN && animId <= ANIM_DEFAULT_SEAT_IDLE)
        return true;
    if (animId == ANIM_DEFAULT_ATM)
        return true;

    // idle chat
    if (animId == ANIM_DEFAULT_IDLE_CHAT)
        return true;

    return false;
}

static bool IsRelevantAnimation(unsigned short group, short animId)
{
    switch (group)
    {
    case ANIM_GROUP_DEFAULT:
        return IsRelevantDefaultAnimation(animId);
    case ANIM_GROUP_MELEE_1:
    case ANIM_GROUP_MELEE_2:
    case ANIM_GROUP_MELEE_3:
    case ANIM_GROUP_MELEE_4:
    case ANIM_GROUP_BBBAT_1:
    case ANIM_GROUP_GCLUB_1:
    case ANIM_GROUP_KNIFE_1:
    case ANIM_GROUP_SWORD_1:
    case ANIM_GROUP_DILDO_1:
    case ANIM_GROUP_FLOWERS_1:
    case ANIM_GROUP_CSAW_1:
    case ANIM_GROUP_KICK_STD:
    case ANIM_GROUP_PISTLWHP:
    case ANIM_GROUP_STEALTH_KN:
    case ANIM_GROUP_BEACH:
    case ANIM_GROUP_SUNBATHE:
    case ANIM_GROUP_PLAYIDLES:
    case ANIM_GROUP_RIOT:
    case ANIM_GROUP_GANGS:
    case ANIM_GROUP_ATTRACTORS:
    case ANIM_GROUP_SWIM:
    case ANIM_GROUP_INT_HOUSE:
    case ANIM_GROUP_INT_OFFICE:
    case ANIM_GROUP_INT_SHOP:
        return true;
    default:
        return false;
    }
}

// the association with the biggest blend among the whitelisted groups
static CAnimBlendAssociation* FindRelevantAssociation(CPed* ped)
{
    if (ped == nullptr || ped->m_pRwClump == nullptr)
        return nullptr;

    CAnimBlendAssociation* best = nullptr;
    for (CAnimBlendAssociation* assoc = RpAnimBlendClumpGetFirstAssociation(ped->m_pRwClump); assoc;
         assoc = RpAnimBlendGetNextAssociation(assoc))
    {
        if (!assoc->m_bPlaying || assoc->m_fBlendAmount <= 0.0f)
            continue;
        if (!IsRelevantAnimation(assoc->m_nAnimGroup, assoc->m_nAnimId))
            continue;
        if (best == nullptr || assoc->m_fBlendAmount > best->m_fBlendAmount)
            best = assoc;
    }
    return best;
}

// CAnimManager::BlendAnimation wants the global id (the one in eAnimations.h); in a loaded group the id can be
// read either way, so accept both and return the global one (-1 when the animation can't be played)
static int NormalizeAnimId(int group, int animId)
{
    CAnimBlendAssocGroup* groups = GetAnimAssocGroups();
    if (groups == nullptr || group < 0 || group >= CAnimManager::ms_numAnimAssocDefinitions)
        return -1;

    CAnimBlendAssocGroup& assocGroup = groups[group];
    if (assocGroup.m_pAnimBlock == nullptr || !assocGroup.m_pAnimBlock->bLoaded || assocGroup.m_nNumAnimations == 0)
        return -1;

    const int offset = assocGroup.m_nIdOffset;
    const int count = (int)assocGroup.m_nNumAnimations;
    if (animId >= offset && animId < offset + count)
        return animId;
    if (animId >= 0 && animId < count)
        return animId + offset;
    return -1;
}

static bool IsCarTask(int taskType)
{
    return taskType == TASK_COMPLEX_ENTER_CAR_AS_DRIVER || taskType == TASK_COMPLEX_ENTER_CAR_AS_PASSENGER ||
           taskType == TASK_COMPLEX_LEAVE_CAR;
}

static int8_t SanitizeDoor(int door)
{
    return (door == 8 || door == 9 || door == 11) ? (int8_t)door : (int8_t)0;
}

CNetworkPed::CNetworkPed(pedid_t pedid, int modelId, ePedType pedType, CVector pos, unsigned char createdBy, char specialModelName[], bool createNow)
{
    m_pedId = pedid;
    m_nPedType = pedType;
    m_bSyncing = false;
    m_nCreatedBy = createdBy;
    m_nModelId = modelId;
    m_vecLastPos = pos;
    if (specialModelName)
    {
        memcpy(m_szSpecialModelName, specialModelName, sizeof(m_szSpecialModelName));
        m_szSpecialModelName[sizeof(m_szSpecialModelName) - 1] = '\0';
    }

    if (!createNow)
    {
        m_bStreamedOut = true;
        return;
    }

    CreateGamePed(pos);
}

bool CNetworkPed::CreateGamePed(CVector pos)
{
    int modelId = m_nModelId;
    ePedType pedType = m_nPedType;
    char* specialModelName = m_szSpecialModelName;

    // reject ids that are not ped models (a corrupted/foreign packet would crash the streaming code)
    if (modelId < 0 || modelId > 299 || !CModelInfo::ms_modelInfoPtrs[modelId]
        || CModelInfo::ms_modelInfoPtrs[modelId]->GetModelType() != MODEL_INFO_PED)
        return false;

    if (modelId >= 290 && modelId <= 299)
        CStreaming::RequestSpecialModel(modelId, specialModelName, 0);
    else
        CStreaming::RequestModel(modelId, 0);

    CStreaming::LoadAllRequestedModels(false);

    if (CStreaming::ms_aInfoForModel[modelId].m_nLoadState != LOADSTATE_LOADED)
        return false;

    if (pedType == PED_TYPE_COP)
    {
        switch (modelId) 
        {
        case MODEL_LAPDM1:
            modelId = COP_TYPE_LAPDM1;
            break;
        case MODEL_CSHER:
            modelId = COP_TYPE_CSHER;
            break;
        case MODEL_SWAT:
            modelId = COP_TYPE_SWAT1;
            break;
        case MODEL_FBI:
            modelId = COP_TYPE_FBI;
            break;
        case MODEL_ARMY:
            modelId = COP_TYPE_ARMY;
            break;
        }
    }

    if (pedType == PED_TYPE_COP)
    {
        m_pPed = new CCopPed((eCopType)modelId);
    }
    else if (pedType == PED_TYPE_MEDIC || pedType == PED_TYPE_FIREMAN)
    {
        m_pPed = new CEmergencyPed(pedType, modelId);
    }
    else
    {
        m_pPed = new CCivilianPed(pedType, modelId);
    }

    // ped pool limit reached; the caller drops this network ped
    if (!m_pPed)
        return false;

    m_pPed->RegisterReference((CEntity**)&m_pPed);

    m_pPed->m_nCreatedBy = 2;
    m_pPed->m_pIntelligence->SetPedDecisionMakerType(-1);
    m_pPed->m_pIntelligence->SetSeeingRange(30.0);
    m_pPed->m_pIntelligence->SetHearingRange(30.0);
    m_pPed->m_pIntelligence->m_fDmRadius = 0.0f;
    m_pPed->m_pIntelligence->m_nDmNumPedsToScan = 0;
    
    m_pPed->SetPosn(pos);
    m_pPed->SetOrientation(0.f, 0.f, 0.f);
    CWorld::Add(m_pPed);

    // keep the interior the record knows (a remote copy created while we were outside has no area yet)
    if (m_nAreaCode != 0)
        m_pPed->m_nAreaCode = m_nAreaCode;

    // THIS IS AN EXPERIMENTAL SOLUTION FOR THE 0x4D68BA CRASH
    m_pPed->m_bStreamingDontDelete = true;

    m_pPed->m_fHealth = m_fHealth;
    m_bStreamedOut = false;
    return true;
}

void CNetworkPed::DestroyGamePed()
{
    // the association belongs to the clump that is going away, and the block it played from must be free again
    ReleaseSyncedAnimBlock();
    m_pSyncedAnim = nullptr;
    m_nSkipPosSyncUntil = 0;

    if (m_pPed)
    {
        m_pPed->CleanUpOldReference((CEntity**)&m_pPed);

        if (m_pPed->m_matrix && m_pPed->m_matrix->m_pOwner)
        {
            if (m_nBlipHandle != -1)
            {
                CRadar::ClearBlipForEntity(eBlipType::BLIP_CHAR, CPools::GetPedRef(m_pPed));
                m_nBlipHandle = -1;
            }

            if (m_pPed->m_nPedFlags.bInVehicle)
            {
                plugin::Command<Commands::WARP_CHAR_FROM_CAR_TO_COORD>(CPools::GetPedRef(m_pPed), 0.f, 0.f, 0.f);
            }

            CWorld::Remove(m_pPed);
            //CWorld::RemoveReferencesToDeletedObject(m_pPed);
            m_pPed->Remove();
            delete m_pPed;
        }
    }
    m_pPed = nullptr;
}

void CNetworkPed::StreamOut()
{
    if (m_bSyncing || !m_pPed)
        return;

    m_vecLastPos = m_pPed->GetPosition();
    m_fHealth = m_pPed->m_fHealth;
    DestroyGamePed();
    m_bHasPosError = false;
    m_bStreamedOut = true;
}

bool CNetworkPed::StreamIn()
{
    if (!m_bStreamedOut)
        return m_pPed != nullptr;

    // suppressed interior duplicate: keep only the record until its condition goes away
    if (m_bSuppressedDuplicate)
        return false;

    return CreateGamePed(m_vecLastPos);
}

// B2 handover: the game called CWorld::Remove on a ped we host. Keep the record as a remote streamed out copy of
// another player (the game finishes deleting the game ped right after the hook) and offer it to the server.
void CNetworkPed::Release()
{
    if (!m_pPed || !m_pPed->IsVTableValid())
        return;

    m_vecLastPos = m_pPed->GetPosition();
    m_fHealth = m_pPed->m_fHealth;
    if (m_pPed->m_nAreaCode != 0)
        m_nAreaCode = m_pPed->m_nAreaCode;

    Packets::Peds::PedRelease packet{};
    packet.pedid = m_pedId;
    packet.pos = m_vecLastPos;
    packet.heading = m_pPed->GetHeading();
    packet.health = m_fHealth;
    packet.areaCode = m_pPed->m_nAreaCode;
    packet.reason = 0;
    GetPacketFactory().Send(packet);

    // same clean up as DestroyGamePed but without removing / deleting the game ped: the game is about to do it
    ReleaseSyncedAnimBlock();
    m_pSyncedAnim = nullptr;
    m_nSkipPosSyncUntil = 0;

    if (m_nBlipHandle != -1)
    {
        CRadar::ClearBlipForEntity(eBlipType::BLIP_CHAR, CPools::GetPedRef(m_pPed));
        m_nBlipHandle = -1;
    }

    m_pPed->CleanUpOldReference((CEntity**)&m_pPed);

    m_pPed = nullptr;
    m_bSyncing = false;
    m_bStreamedOut = true;
    m_bHasPosError = false;
}

// destroy the game ped but keep the record: another player's copy of an interior ped we already have locally
void CNetworkPed::SuppressDuplicate(unsigned char areaCode)
{
    if (m_bSyncing)
        return;

    if (m_pPed)
    {
        m_vecLastPos = m_pPed->GetPosition();
        m_fHealth = m_pPed->m_fHealth;
        if (m_pPed->m_nAreaCode != 0)
            m_nAreaCode = m_pPed->m_nAreaCode;
        DestroyGamePed();
    }

    if (areaCode != 0)
        m_nAreaCode = areaCode;

    m_bHasPosError = false;
    m_bStreamedOut = true;
    m_bSuppressedDuplicate = true;
}

CNetworkPed::~CNetworkPed()
{
    // the record goes away (as a copy or because it was taken over by us): the block reference must go too
    ReleaseSyncedAnimBlock();

    if (m_bSyncing)
    {
        if (m_pPed)
        {
            m_pPed->CleanUpOldReference((CEntity**)&m_pPed);
        }

        Packets::Peds::PedRemove packet{};
        packet.pedid = m_pedId;
        GetPacketFactory().Send(packet);
    }
    else
    {
        DestroyGamePed();
    }
    m_pPed = nullptr;
}

CNetworkPed* CNetworkPed::CreateHosted(CPed* ped)
{
    ped->field_54C += 5000; // m_nTimeTillWeNeedThisPed

    CNetworkPed* networkPed = new CNetworkPed();

    networkPed->m_pPed = ped;
    ped->RegisterReference((CEntity**)&networkPed->m_pPed);

    networkPed->m_pedId = CNetworkPedManager::AllocatePedId();
    networkPed->m_nCreatedBy = ped->m_nCreatedBy;
    networkPed->m_nModelId = ped->m_nModelIndex;
    networkPed->m_nAreaCode = ped->m_nAreaCode;
    networkPed->m_bSyncing = true;

    CNetworkPedManager::Add(networkPed);

    Packets::Peds::PedSpawn packet{};
    packet.pedid = networkPed->m_pedId;
    packet.modelId = static_cast<eModelID>(ped->m_nModelIndex);
    packet.pos = ped->m_matrix->pos;
    packet.pedType = static_cast<ePedType>(ped->m_nPedType);
    packet.createdBy = static_cast<eCharCreatedBy>(ped->m_nCreatedBy);

    if (packet.modelId >= MODEL_SPECIAL01 && packet.modelId <= MODEL_SPECIAL10)
    {
        strcpy_s(packet.specialModelName, PedHooks::ms_aszLoadedSpecialModels[packet.modelId - MODEL_SPECIAL01]);
        packet.specialModelName[7] = '\0';
    }
    GetPacketFactory().Send(packet);

    return networkPed;
}

void CNetworkPed::WarpIntoVehicleDriver(CVehicle* vehicle)
{
    assert(m_pPed != nullptr);

    if (!vehicle->IsVTableValid() || !m_pPed->IsVTableValid())
    {
        return;
    }

    if (m_pPed->m_nPedFlags.bInVehicle && m_pPed->m_pVehicle)
    {
        RemoveFromVehicle(m_pPed->m_pVehicle);
    }

    m_pPed->m_pIntelligence->FlushImmediately(false);

    if (!m_bSyncing)
    {
        m_pPed->m_nPedFlags.CantBeKnockedOffBike = 1; // 1 - never
    }

    auto task = CTaskSimpleCarSetPedInAsDriver(vehicle, nullptr);
    task.m_bWarpingInToCar = true;
    task.ProcessPed(m_pPed);
}

void CNetworkPed::WarpIntoVehiclePassenger(CVehicle* vehicle, int seatid)
{
    assert(m_pPed != nullptr);

    if (!vehicle->IsVTableValid() || !m_pPed->IsVTableValid())
    {
        return;
    }

    if (m_pPed->m_nPedFlags.bInVehicle && m_pPed->m_pVehicle)
    {
        RemoveFromVehicle(m_pPed->m_pVehicle);
    }

    m_pPed->m_pIntelligence->FlushImmediately(false);

    if (!m_bSyncing)
    {
        m_pPed->m_nPedFlags.CantBeKnockedOffBike = 1; // 1 - never
    }

    int doorId = CCarEnterExit::ComputeTargetDoorToEnterAsPassenger(vehicle, seatid);
    auto task = CTaskSimpleCarSetPedInAsPassenger(vehicle, doorId, nullptr);
    task.m_bWarpingInToCar = true;
    task.ProcessPed(m_pPed);
}

void CNetworkPed::RemoveFromVehicle(CVehicle* vehicle)
{
    assert(m_pPed != nullptr);

    if (!vehicle->IsVTableValid() || !m_pPed->IsVTableValid())
    {
        return;
    }

    m_pPed->m_pIntelligence->m_TaskMgr.SetTask(nullptr, TASK_PRIMARY_PRIMARY, false);

    if (!m_bSyncing)
    {
        m_pPed->m_nPedFlags.CantBeKnockedOffBike = 2; // 2 - normal
    }

    auto task = CTaskSimpleCarSetPedOut(vehicle, 1, false);
    task.m_bWarpingOutOfCar = true;
    task.ProcessPed(m_pPed);

    m_pPed->m_pIntelligence->FlushImmediately(true); // create a default primary task (fix bug)
}

void CNetworkPed::ClaimOnRelease()
{
    if (m_bClaimOnRelease || m_bSyncing)
        return;

    Packets::Peds::PedClaimOnRelease packet{};
    packet.pedid = m_pedId;
    GetPacketFactory().Send(packet);

    m_bClaimOnRelease = true;
}

void CNetworkPed::CancelClaim()
{
    if (!m_bClaimOnRelease || m_bSyncing)
        return;

    Packets::Peds::PedCancelClaim packet{};
    packet.pedid = m_pedId;
    GetPacketFactory().Send(packet);

    m_bClaimOnRelease = false;
}

void CNetworkPed::ApplyWeaponSnapshot(Packets::Players::SWeaponSnapshot& weaponSnapshot)
{
    if (m_pPed == nullptr)
    {
        return;
    }

    // TODO refactor CUtil
    CUtil::GiveWeaponByPacket(this, weaponSnapshot.iWeaponType, weaponSnapshot.nAmmo);
    m_pPed->m_aWeapons[m_pPed->m_nActiveWeaponSlot].m_nState = static_cast<eWeaponState>(weaponSnapshot.iWeaponState);
}

// the association can be destroyed by the game (damage, task changes) at any time
static bool IsAssociationAlive(CPed* ped, CAnimBlendAssociation* target)
{
    if (ped == nullptr || ped->m_pRwClump == nullptr || target == nullptr)
        return false;

    for (CAnimBlendAssociation* assoc = RpAnimBlendClumpGetFirstAssociation(ped->m_pRwClump); assoc;
         assoc = RpAnimBlendGetNextAssociation(assoc))
    {
        if (assoc == target)
            return true;
    }
    return false;
}

void CNetworkPed::ReleaseSyncedAnimBlock()
{
    if (m_nSyncedAnimBlock < 0)
        return;

    // never twice: the index is the only owner of the reference (a block without our ref is freed by the streaming)
    CAnimManager::RemoveAnimBlockRef(m_nSyncedAnimBlock);
    m_nSyncedAnimBlock = -1;
}

void CNetworkPed::StopSyncedAnimation()
{
    // only stop the association we blended ourselves, and only while it is still the one we put there
    if (m_pSyncedAnim && IsAssociationAlive(m_pPed, m_pSyncedAnim) &&
        m_pSyncedAnim->m_nAnimGroup == m_nSyncedAnimGroup &&
        NormalizeAnimId(m_pSyncedAnim->m_nAnimGroup, m_pSyncedAnim->m_nAnimId) == (int)m_nSyncedAnimId)
    {
        // fade it out (delta -4) and let the clump delete the association once the blend reaches zero; plugin-sdk
        // names 0x4 "freeze last frame", but in the game it is the auto remove flag (UpdateBlend)
        m_pSyncedAnim->m_nFlags |= (unsigned short)ANIMATION_FREEZE_LAST_FRAME;
        m_pSyncedAnim->m_fBlendDelta = -4.0f;
    }

    m_pSyncedAnim = nullptr;
    ReleaseSyncedAnimBlock();
}

bool CNetworkPed::IsPosSyncSkipped()
{
    if (m_nSkipPosSyncUntil == 0)
        return false;

    uint32_t now = CConfigLoader::GetSyncTime();
    if ((int32_t)(m_nSkipPosSyncUntil - now) > 0)
        return true;

    // the task took too long (the ped got stuck): let the normal position sync put it in / take it out
    m_nSkipPosSyncUntil = 0;
    return false;
}

void CNetworkPed::ApplyTaskState(Packets::Peds::PedTaskState& packet)
{
    if (!CConfigLoader::ms_bNpcTaskSync)
        return;

    CPed* ped = m_pPed;
    if (m_bSyncing || m_bStreamedOut || ped == nullptr || !ped->IsVTableValid() || ped->m_pIntelligence == nullptr)
        return;

    // ignore a repeated or older state (uint8 arithmetic: works across the wrap); a jump far back is a new
    // syncer that started counting from its own value, so it has to be accepted
    int8_t serialDelta = (int8_t)(uint8_t)(packet.serial - m_nTaskSerial);
    if (m_bHasTaskSerial && serialDelta <= 0 && serialDelta > -32)
        return;

    m_nTaskSerial = packet.serial;
    m_bHasTaskSerial = true;

    uint32_t now = CConfigLoader::GetSyncTime();

    if (packet.hasVehicle)
    {
        CNetworkVehicle* pNetworkVehicle = CNetworkVehicleManager::GetVehicle(packet.vehicleid);
        CVehicle* pVehicle = pNetworkVehicle != nullptr && !pNetworkVehicle->m_bStreamedOut
                                 ? pNetworkVehicle->m_pVehicle
                                 : nullptr;

        if (pVehicle != nullptr && pVehicle->IsVTableValid())
        {
            bool bInVehicle = ped->m_nPedFlags.bInVehicle != 0;

            if (packet.taskType == TASK_COMPLEX_ENTER_CAR_AS_DRIVER)
            {
                if (!bInVehicle && DistanceBetweenPoints(ped->GetPosition(), pVehicle->GetPosition()) < 4.0f)
                {
                    ped->m_pIntelligence->m_TaskMgr.SetTask(
                        new CTaskComplexEnterCarAsDriver(pVehicle), TASK_PRIMARY_PRIMARY, false);
                    m_nSkipPosSyncUntil = now + TASK_SYNC_DURATION;
                    m_bTaskSyncExpectInside = true;
                }
            }
            else if (packet.taskType == TASK_COMPLEX_ENTER_CAR_AS_PASSENGER)
            {
                if (!bInVehicle && DistanceBetweenPoints(ped->GetPosition(), pVehicle->GetPosition()) < 4.0f)
                {
                    int seat = packet.seat < 0 ? 0 : std::clamp((int)packet.seat, 0, 7);
                    ped->m_pIntelligence->m_TaskMgr.SetTask(
                        new CTaskComplexEnterCarAsPassenger(pVehicle, seat, false), TASK_PRIMARY_PRIMARY, false);
                    m_nSkipPosSyncUntil = now + TASK_SYNC_DURATION;
                    m_bTaskSyncExpectInside = true;
                }
            }
            else if (packet.taskType == TASK_COMPLEX_LEAVE_CAR)
            {
                if (bInVehicle && ped->m_pVehicle == pVehicle)
                {
                    ped->m_pIntelligence->m_TaskMgr.SetTask(
                        new CTaskComplexLeaveCar(pVehicle, 0, 0, true, false), TASK_PRIMARY_PRIMARY, false);
                    m_nSkipPosSyncUntil = now + TASK_SYNC_DURATION;
                    m_bTaskSyncExpectInside = false;
                }
            }
        }
    }

    if (!packet.hasAnim)
    {
        StopSyncedAnimation();
        return;
    }

    int group = packet.animGroup;
    CAnimBlendAssocGroup* groups = GetAnimAssocGroups();
    if (groups == nullptr || group < 0 || group >= CAnimManager::ms_numAnimAssocDefinitions || ped->m_pRwClump == nullptr)
    {
        // the animation can't be played here (unknown group): don't keep the previous one playing
        StopSyncedAnimation();
        return;
    }

    const int blockIndex = GetAnimBlockIndex(groups[group]);
    if (blockIndex < 0)
    {
        StopSyncedAnimation();
        return;
    }

    // the association points into the block, so the streaming must not free it while it plays: while it is still
    // loading, ask for it and let this state go (the syncer resends it every second)
    if (blockIndex != 0 && !CAnimManager::ms_aAnimBlocks[blockIndex].bLoaded)
        CStreaming::RequestModel(ANIM_BLOCK_MODEL_BASE + blockIndex, eStreamingFlags::GAME_REQUIRED);

    int animId = NormalizeAnimId(group, packet.animId);
    if (animId < 0)
    {
        // the animation can't be played here (block not streamed): don't keep the previous one playing
        StopSyncedAnimation();
        return;
    }

    // the game may have deleted it already (then it is not ours to stop anymore, and its ref is not needed either)
    if (m_pSyncedAnim && !IsAssociationAlive(ped, m_pSyncedAnim))
    {
        ReleaseSyncedAnimBlock();
        m_pSyncedAnim = nullptr;
    }

    if (m_pSyncedAnim && (m_nSyncedAnimGroup != group || m_nSyncedAnimId != animId))
        StopSyncedAnimation();

    if (m_pSyncedAnim == nullptr)
    {
        // stopping the previous animation may have dropped the last reference on this very block (two groups can
        // share one): never blend into a block that is gone, ask for it and let the next state play it
        if (blockIndex != 0 && !CAnimManager::ms_aAnimBlocks[blockIndex].bLoaded)
        {
            CStreaming::RequestModel(ANIM_BLOCK_MODEL_BASE + blockIndex, eStreamingFlags::GAME_REQUIRED);
            return;
        }

        // keep the block in memory until we let this animation go (block 0, `ped`, is always loaded)
        if (blockIndex != 0 && m_nSyncedAnimBlock != blockIndex)
        {
            ReleaseSyncedAnimBlock();
            CAnimManager::AddAnimBlockRef(blockIndex);
            m_nSyncedAnimBlock = blockIndex;
        }

        m_pSyncedAnim = CAnimManager::BlendAnimation(ped->m_pRwClump, group, animId, 4.0f);
        m_nSyncedAnimGroup = (uint16_t)group;
        m_nSyncedAnimId = (uint16_t)animId;
    }
}

void CNetworkPed::UpdateTaskSync()
{
    if (!CConfigLoader::ms_bNpcTaskSync || !m_bSyncing)
        return;

    // hosted ped: if the record was a copy before, the block of the animation the copy played is not ours anymore
    ReleaseSyncedAnimBlock();

    CPed* ped = m_pPed;
    if (m_bStreamedOut || ped == nullptr || !ped->IsVTableValid() || ped->m_pIntelligence == nullptr)
        return;

    CTaskManager& taskManager = ped->m_pIntelligence->m_TaskMgr;

    uint16_t taskType = (uint16_t)TASK_NONE;
    CTask* rootTask = taskManager.m_aPrimaryTasks[TASK_PRIMARY_PRIMARY];
    if (rootTask != nullptr)
    {
        int type = rootTask->GetTaskType();
        if (type >= 0 && type <= 0xFFFF)
            taskType = (uint16_t)type;
    }

    bool hasVehicle = false;
    vehicleid_t vehicleId{};
    int8_t seat = -1;
    int8_t door = 0;

    if (taskType == TASK_COMPLEX_ENTER_CAR_AS_DRIVER || taskType == TASK_COMPLEX_ENTER_CAR_AS_PASSENGER)
    {
        CTaskComplexEnterCar* enterTask = (CTaskComplexEnterCar*)rootTask;
        CVehicle* target = enterTask->m_pTargetVehicle;

        if (target != nullptr && target->IsVTableValid())
        {
            CNetworkVehicle* pNetworkVehicle = CNetworkVehicleManager::GetVehicle(target);
            if (pNetworkVehicle != nullptr)
            {
                hasVehicle = true;
                vehicleId = pNetworkVehicle->m_vehicleId;
                door = SanitizeDoor(enterTask->m_nTargetDoor);
                seat = enterTask->m_bAsDriver ? -1 : (int8_t)std::clamp(enterTask->m_nTargetSeat, 0, 7);
            }
        }
    }
    else if (taskType == TASK_COMPLEX_LEAVE_CAR)
    {
        CTaskComplexLeaveCar* leaveTask = (CTaskComplexLeaveCar*)rootTask;
        CVehicle* target = leaveTask->m_pTargetVehicle;

        if (target != nullptr && target->IsVTableValid())
        {
            CNetworkVehicle* pNetworkVehicle = CNetworkVehicleManager::GetVehicle(target);
            if (pNetworkVehicle != nullptr)
            {
                hasVehicle = true;
                vehicleId = pNetworkVehicle->m_vehicleId;
                door = SanitizeDoor(leaveTask->m_nTargetDoor);
            }
        }
    }

    bool hasAnim = false;
    uint16_t animGroup = 0;
    uint16_t animId = 0;

    // seated animations belong to the car, the position sync covers the ped from the driver / passenger packet
    if (!ped->m_nPedFlags.bInVehicle)
    {
        if (CAnimBlendAssociation* assoc = FindRelevantAssociation(ped))
        {
            int id = NormalizeAnimId(assoc->m_nAnimGroup, assoc->m_nAnimId);
            if (id >= 0)
            {
                hasAnim = true;
                animGroup = assoc->m_nAnimGroup;
                animId = (uint16_t)id;
            }
        }
    }

    bool changed = !m_bHasSentTaskState || taskType != m_nLastSentTaskType || hasVehicle != m_bLastSentHasVehicle ||
                   vehicleId != m_nLastSentVehicleId || seat != m_nLastSentSeat || door != m_nLastSentDoor ||
                   hasAnim != m_bLastSentHasAnim || animGroup != m_nLastSentAnimGroup || animId != m_nLastSentAnimId;
    if (!changed)
        return;

    uint32_t now = CConfigLoader::GetSyncTime();

    // entering / leaving starts (and ends) at once: the rest of the state is limited to one packet per second
    bool importantTask = IsCarTask(taskType) || IsCarTask(m_nLastSentTaskType);
    if (!importantTask && m_bHasSentTaskState && (uint32_t)(now - m_nLastTaskStateSentAt) < TASK_SYNC_SEND_INTERVAL)
        return;

    Packets::Peds::PedTaskState packet{};
    packet.pedid = m_pedId;
    packet.taskType = taskType;
    packet.hasVehicle = hasVehicle;
    packet.vehicleid = vehicleId;
    packet.seat = seat;
    packet.door = door;
    packet.hasAnim = hasAnim;
    packet.animGroup = animGroup;
    packet.animId = animId;
    packet.serial = ++m_nTaskSerial;

    GetPacketFactory().Send(packet);

    m_bHasSentTaskState = true;
    m_nLastSentTaskType = taskType;
    m_bLastSentHasVehicle = hasVehicle;
    m_nLastSentVehicleId = vehicleId;
    m_nLastSentSeat = seat;
    m_nLastSentDoor = door;
    m_bLastSentHasAnim = hasAnim;
    m_nLastSentAnimGroup = animGroup;
    m_nLastSentAnimId = animId;
    m_nLastTaskStateSentAt = now;
}
