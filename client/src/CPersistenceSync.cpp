#include "stdafx.h"
#include "CPersistenceSync.h"
#include "CCutsceneMgr.h"
#include "CStreaming.h"
#include "CClothes.h"
#include "CWeaponInfo.h"

static constexpr unsigned int PERSIST_SEND_INTERVAL = 10000;

static bool ms_bReceived = false;   // the server told us whether it keeps states
static bool ms_bEnabled = false;
static bool ms_bPendingApply = false;
static Packets::Players::SPersistData ms_pendingData{};
static unsigned int ms_nLastSendTime = 0;

// last position outside interiors (positions inside one aren't restored)
static bool ms_bHasOutdoorPos = false;
static CVector ms_vecLastOutdoorPos{};
static float ms_fLastOutdoorHeading = 0.0f;

void CPersistenceSync::Reset()
{
    ms_bReceived = false;
    ms_bEnabled = false;
    ms_bPendingApply = false;
    ms_nLastSendTime = 0;
}

void CPersistenceSync::HandleState(Packets::Players::PlayerPersistState* pPacket)
{
    ms_bReceived = true;
    ms_bEnabled = pPacket->enabled;
    ms_bPendingApply = pPacket->enabled && pPacket->hasData;
    if (ms_bPendingApply)
    {
        ms_pendingData = pPacket->data;
    }
}

bool CPersistenceSync::CanApplyOrCollect()
{
    CPlayerPed* pPlayer = FindPlayerPed(0);
    if (!pPlayer || !pPlayer->m_pPlayerData || !pPlayer->m_pPlayerData->m_pPedClothesDesc)
        return false;

    if (CCutsceneMgr::ms_running || CStatsSync::ms_nRemoteProcessingDepth > 0)
        return false;

    // dead or busted: the respawn changes the state, wait for it
    return CWorld::Players[0].m_nPlayerState == PLAYERSTATE_PLAYING && pPlayer->m_fHealth > 0.0f;
}

static void LoadWeaponModel(eWeaponType weaponType)
{
    int model = CWeaponInfo::GetWeaponInfo(weaponType, 1)->m_nModelId1;
    if (model > 0 && CStreaming::ms_aInfoForModel[model].m_nLoadState != LOADSTATE_LOADED)
    {
        CStreaming::RequestModel(model, eStreamingFlags::GAME_REQUIRED);
        CStreaming::LoadAllRequestedModels(false);
    }
}

void CPersistenceSync::Apply(const Packets::Players::SPersistData& data)
{
    CPlayerPed* pPlayer = FindPlayerPed(0);
    CPlayerInfo& info = CWorld::Players[0];

    for (int i = 0; i < 224; i++)
        CStats::StatTypesInt[i] = data.intStats[i];

    for (int i = 0; i < 83; i++)
        CStats::StatTypesFloat[i] = data.floatStats[i];

    info.m_nMoney = data.money;
    info.m_nDisplayMoney = data.money;

    float maxHealth = std::clamp(CStats::GetStatValue(STAT_MAX_HEALTH) / 5.69f, 100.0f, 176.0f);
    info.m_nMaxHealth = (unsigned char)maxHealth;
    pPlayer->m_fMaxHealth = maxHealth;
    pPlayer->m_fHealth = std::clamp(data.health, 1.0f, maxHealth);
    pPlayer->m_fArmour = std::clamp(data.armour, 0.0f, (float)std::max<unsigned char>(info.m_nMaxArmour, 100));

    pPlayer->m_nFightingStyle = data.fightingStyle;

    pPlayer->ClearWeapons();
    for (int slot = 0; slot < 13; slot++)
    {
        eWeaponType weaponType = (eWeaponType)data.weaponTypes[slot];
        if (weaponType == WEAPON_UNARMED)
            continue;

        LoadWeaponModel(weaponType);
        pPlayer->GiveWeapon(weaponType, std::max(data.weaponAmmo[slot], 1u), false);
    }
    pPlayer->SetCurrentWeapon((int)data.activeWeaponSlot);

    // the clothes are resent to the others by CStatsSync::ProcessClothes
    *pPlayer->m_pPlayerData->m_pPedClothesDesc = data.clothes;
    if (pPlayer->m_pRwClump)
    {
        CClothes::RebuildPlayer(pPlayer, false);
    }

    if (data.hasPosition && !pPlayer->m_nPedFlags.bInVehicle)
    {
        CVector pos(data.position[0], data.position[1], data.position[2]);
        CStreaming::LoadScene(&pos);
        pPlayer->Teleport(pos, false);
        pPlayer->m_fCurrentRotation = data.heading;
        pPlayer->m_fAimingRotation = data.heading;
        pPlayer->SetHeading(data.heading);
        pPlayer->UpdateRwMatrix();
    }

    CStatsSync::NotifyChanged();
    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Se restauro tu estado guardado en el servidor.");
}

bool CPersistenceSync::Collect(Packets::Players::SPersistData& data)
{
    CPlayerPed* pPlayer = FindPlayerPed(0);
    CPlayerInfo& info = CWorld::Players[0];

    for (int i = 0; i < 224; i++)
        data.intStats[i] = CStats::StatTypesInt[i];

    for (int i = 0; i < 83; i++)
        data.floatStats[i] = CStats::StatTypesFloat[i];

    data.money = info.m_nMoney;
    data.health = pPlayer->m_fHealth;
    data.armour = pPlayer->m_fArmour;
    data.fightingStyle = (uint8_t)pPlayer->m_nFightingStyle;
    data.activeWeaponSlot = std::min<uint8_t>(pPlayer->m_nActiveWeaponSlot, 12);

    for (int slot = 0; slot < 13; slot++)
    {
        const CWeapon& weapon = pPlayer->m_aWeapons[slot];
        bool valid = weapon.m_eWeaponType > WEAPON_UNARMED && weapon.m_eWeaponType <= 46;
        data.weaponTypes[slot] = valid ? (uint8_t)weapon.m_eWeaponType : 0;
        data.weaponAmmo[slot] = valid ? weapon.m_nTotalAmmo : 0;
    }

    data.clothes = *pPlayer->m_pPlayerData->m_pPedClothesDesc;

    if (pPlayer->m_nAreaCode == 0 && CGame::currArea == 0)
    {
        ms_bHasOutdoorPos = true;
        ms_vecLastOutdoorPos = pPlayer->GetPosition();
        ms_fLastOutdoorHeading = pPlayer->m_fCurrentRotation;
    }

    data.hasPosition = ms_bHasOutdoorPos;
    data.position[0] = ms_vecLastOutdoorPos.x;
    data.position[1] = ms_vecLastOutdoorPos.y;
    data.position[2] = ms_vecLastOutdoorPos.z;
    data.heading = ms_fLastOutdoorHeading;
    return true;
}

void CPersistenceSync::Process(unsigned int tickCount)
{
    if (!CNetwork::m_bAuthenticated || !ms_bReceived || !ms_bEnabled)
        return;

    if (!CanApplyOrCollect())
        return;

    if (ms_bPendingApply)
    {
        ms_bPendingApply = false;
        Apply(ms_pendingData);
        ms_nLastSendTime = tickCount;
        return;
    }

    if (ms_nLastSendTime != 0 && tickCount < ms_nLastSendTime + PERSIST_SEND_INTERVAL)
        return;

    Packets::Players::PlayerPersistState packet{};
    packet.enabled = true;
    packet.hasData = Collect(packet.data);
    GetPacketFactory().Send(packet);
    ms_nLastSendTime = tickCount;
}
