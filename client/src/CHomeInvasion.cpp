#include "stdafx.h"
#include "CHomeInvasion.h"
#include "CObjectSync.h"
#include "CTestMode.h"
#include "CCoopMission.h"
#include "CMissionMode.h"
#include "CMissionMirror.h"
#include "COpCodeSync.h"
#include "Commands/CommandHooks.h"
#include "network/packets/home_invasion.h"
#include <algorithm>
#include <cmath>
#include <map>

// Adapted from Karimov-Akbar/sa-coop Missions.cpp (MIT): mission look and UpdateOwnNoise.
// gta-reversed: PedClothesDesc::GetIsWearingBalaclava, CClothes::RebuildPlayer,
// CPlayerPed::ProcessAnimGroups; Events/EventGlobalGroup.cpp::GetSoundLevel.
namespace
{
using P = Packets::Scripts::HomeInvasion;
constexpr uint32_t noiseVar = 26820;
P session;
CRunningScript* active = nullptr;
uint32_t nextEpoch = 0, inputSequence = 0;
DWORD announced = 0, heard = 0, sent = 0, lastFrame = 0;
uint32_t noiseTotal = 0;
bool ownLook = false;
uint32_t ownModel = 0, ownTexture = 0;
int dressedPed = -1;
struct Input { uint32_t sequence = 0; DWORD at = 0; uint32_t noiseTotal = 0; float pendingNoise = 0; bool holding = false; DWORD enterAt = 0; };
uint32_t appliedCrate = 0;
playerid_t appliedHolder;
DWORD liftedAt = 0;
bool wasEnter = false, atTruck = false;
std::map<uint32_t, bool> locked;
CVector lastHolderPosition;
uint8_t lastHolderArea = 0;
std::map<playerid_t, Input> inputs;

// Local commands must not replace the captured parameters of a mission opcode.
struct NativeScope
{
    int params[32]; OpcodeParameter buffer[NUM_SYNCED_PARAMS]; bool network;
    NativeScope() : network(COpCodeSync::bProcessingNetworkOpcode)
    {
        memcpy(params, ScriptParams, sizeof(params));
        memcpy(buffer, COpCodeSync::scriptParamsBuffer, sizeof(buffer));
        COpCodeSync::BeginLocalCommands();
        COpCodeSync::bProcessingNetworkOpcode = true;
    }
    ~NativeScope()
    {
        memcpy(ScriptParams, params, sizeof(params));
        memcpy(COpCodeSync::scriptParamsBuffer, buffer, sizeof(buffer));
        COpCodeSync::bProcessingNetworkOpcode = network;
        COpCodeSync::EndLocalCommands();
    }
};
bool Enabled()
{
    return CConfigLoader::ms_bCoopHomeInvasion && CConfigLoader::ms_bVanillaScripts &&
        CNetwork::m_bAuthenticated && !CMissionMode::IsIndividual() &&
        !CCoopMission::IsLocalIndividualMission() && !CCoopMission::HasLocalLeft();
}
bool Eligible(CNetworkPlayer* p)
{
    return p && !p->m_bIndividualMode && !p->m_bDead && p->m_pPed &&
        p->m_pPed->IsVTableValid() && p->m_pPed->m_fHealth > 0 &&
        CCoopMission::ShouldIncludeNetworkPlayer(p);
}
bool Owner(CNetworkPlayer* p)
{
    return p && (CCoopMission::IsRunning() ? p->m_playerId == CCoopMission::GetOwnerId() : p->m_bIsHost);
}
bool GuestSession()
{
    auto owner = CNetworkPlayerManager::GetPlayer(session.owner);
    return Enabled() && !CCoopMission::IsScriptAuthority() && !COpCodeSync::IsLocalMissionRunning() &&
        session.active && session.epoch && GetTickCount() - heard < 1500 &&
        Owner(owner) && Eligible(owner) && owner->m_nRunningMission == 24;
}
// Adapted from Karimov-Akbar/sa-coop Objects.cpp (MIT): Held/TakeUp/FollowHolder.
// gta-reversed TaskManager::FindActiveTaskByType; Ped::DropEntityThatThisPedIsHolding.
CEntity* Held(CPed* ped)
{
    if (!ped || !ped->m_pIntelligence) return nullptr;
    for (int type : {307, 308, 309})
        if (auto task = plugin::CallMethodAndReturn<void*, 0x681740>(
            reinterpret_cast<uint8_t*>(ped->m_pIntelligence) + 4, type))
            return *reinterpret_cast<CEntity**>(reinterpret_cast<uint8_t*>(task) + 8);
    return nullptr;
}
CEntity* Taking(CPed* ped)
{
    if (auto held = Held(ped)) return held;
    if (!ped || !ped->m_pIntelligence) return nullptr;
    auto task = ped->m_pIntelligence->m_TaskMgr.FindActiveTaskByType(310);
    return task ? *reinterpret_cast<CEntity**>(reinterpret_cast<uint8_t*>(task) + 12) : nullptr;
}
CPed* Holder(playerid_t id)
{
    if (id == CNetworkPlayerManager::m_localPlayerId) return FindPlayerPed(0);
    auto player = CNetworkPlayerManager::GetPlayer(id);
    return Eligible(player) ? player->m_pPed : nullptr;
}
CObject* Object(uint32_t id)
{
    if (!id) return nullptr;
    if (!CCoopMission::IsScriptAuthority()) return CObjectSync::Resolve(id);
    for (auto [net, object] : CObjectSync::GetPhotoTargets(true))
        if (net == id) return object;
    return nullptr;
}
void LockCrates()
{
    if (session.crate)
        for (auto id : session.crates)
            if (auto object = Object(id); object && object->m_nObjectFlags.bIsLiftable)
            {
                locked.emplace(id, true);
                object->m_nObjectFlags.bIsLiftable = false;
            }
}
void Drop(CPed* ped, CObject* object)
{
    if (!ped || !object || !ped->m_pIntelligence) return;
    if (Held(ped) == object) plugin::CallMethod<0x5E0360>(ped, false);
    // A revoked pickup may still be approaching its target, before Held exists.
    auto& manager = ped->m_pIntelligence->m_TaskMgr;
    for (int i = 0; i < 5; ++i)
    {
        auto root = manager.m_aPrimaryTasks[i];
        for (auto task = root; task; task = task->GetSubTask())
            if (task->GetTaskType() == 310 &&
                *reinterpret_cast<CEntity**>(reinterpret_cast<uint8_t*>(task) + 12) == object)
            {
                if (root->MakeAbortable(ped, ABORT_PRIORITY_IMMEDIATE, nullptr)) manager.SetTask(nullptr, i, false);
                break;
            }
    }
}
void Release()
{
    auto object = Object(appliedCrate);
    if (object)
    {
        Drop(FindPlayerPed(0), object);
        for (auto player : CNetworkPlayerManager::m_pPlayers)
            if (player && player->m_pPed && player->m_pPed->IsVTableValid()) Drop(player->m_pPed, object);
        if (CCoopMission::IsScriptAuthority() && appliedHolder != session.owner)
        {
            CWorld::Remove(object);
            auto position = lastHolderPosition;
            if (auto collision = object->GetColModel()) position.z -= 1.0f + collision->m_boundBox.m_vecMin.z;
            object->SetPosn(position);
            object->m_nAreaCode = lastHolderArea;
            object->UpdateRwMatrix(); object->UpdateRwFrame(); CWorld::Add(object);
            object->m_nObjectFlags.bIsLiftable = true;
            object->m_bUsesCollision = true;
        }
        object->m_bUsesCollision = true;
        if (!CCoopMission::IsScriptAuthority())
        {
            object->SetIsStatic(true);
            object->m_nPhysicalFlags.bDisableMoveForce = true;
            object->m_nPhysicalFlags.bInfiniteMass = true;
        }
    }
    appliedCrate = 0; appliedHolder = playerid_t{}; atTruck = false;
    for (auto [id, liftable] : locked)
        if (auto crate = Object(id)) crate->m_nObjectFlags.bIsLiftable = liftable;
    locked.clear();
}
void TakeUp(CPed* ped, CObject* object)
{
    if (!ped || !ped->m_pIntelligence) return;
    auto task = plugin::CallAndReturn<void*, 0x61A5A0>(0x34);
    if (!task) return;
    plugin::CallMethod<0x6919C0>(task, static_cast<CEntity*>(object), 81);
    alignas(4) uint8_t event[0x18];
    plugin::CallMethod<0x4B0A00>(event, 3, task, false);
    plugin::CallMethodAndReturn<void*, 0x4AB420>(reinterpret_cast<uint8_t*>(ped->m_pIntelligence) + 0x68, event, false);
    plugin::CallMethod<0x4B0A50>(event);
}
void Follow()
{
    if (appliedCrate != session.crate || appliedHolder != session.holder) Release();
    auto object = Object(session.crate);
    auto ped = Holder(session.holder);
    if (!object || !ped || !session.holder.valid()) return;
    lastHolderPosition = ped->GetPosition(); lastHolderArea = ped->m_nAreaCode;
    if (!appliedCrate)
    {
        appliedCrate = session.crate; appliedHolder = session.holder; liftedAt = GetTickCount();
        if (CCoopMission::IsScriptAuthority()) locked.emplace(session.crate, object->m_nObjectFlags.bIsLiftable != 0);
        object->m_nObjectFlags.bIsLiftable = false;
        object->m_nPhysicalFlags.bDisableMoveForce = false;
        object->m_nPhysicalFlags.bInfiniteMass = false;
        object->SetIsStatic(false);
        object->m_bUsesCollision = false;
        if (CCoopMission::IsScriptAuthority()) LockCrates();
        if (session.holder != CNetworkPlayerManager::m_localPlayerId) TakeUp(ped, object);
        else if (!CCoopMission::IsScriptAuthority()) TakeUp(ped, object);
    }
    object->m_nAreaCode = ped->m_nAreaCode;
    // Remote copies can be busy; the reference's fallback follows the carrier's chest.
    if (session.holder != CNetworkPlayerManager::m_localPlayerId &&
        Held(ped) != object && GetTickCount() - liftedAt > 2000)
    {
        RwV3d bone;
        ped->GetBonePosition(bone, 24, true);
        CVector pos(bone.x, bone.y, bone.z);
        CWorld::Remove(object); object->SetPosn(pos);
        object->UpdateRwMatrix(); object->UpdateRwFrame(); CWorld::Add(object);
    }
}
void AnnounceCrate()
{
    ++session.sequence; GetPacketFactory().Send(session); announced = GetTickCount();
}
void FreeCrate()
{
    CMissionMirror::LogEventf("home-invasion release epoch=%u crate=%u holder=%u", session.epoch, session.crate, session.holder.value());
    Release(); session.crate = 0; session.holder = playerid_t{};
    if (session.active && CNetwork::m_bAuthenticated) AnnounceCrate();
}
void OwnerCrates()
{
    auto locals = CTheScripts::LocalVariablesForCurrentMission;
    session.liftable = 0;
    for (int i = 0; i < 7; ++i)
    {
        auto object = CPools::GetObject(locals[117 + i].iParam);
        session.crates[i] = object ? CObjectSync::GetNetworkId(locals[117 + i].iParam) : 0;
        if (object && object->m_nObjectFlags.bIsLiftable) session.liftable |= 1 << i;
        if (!session.crate && object && Taking(FindPlayerPed(0)) == object)
        {
            session.crate = session.crates[i]; session.holder = session.owner;
        }
    }
    if (session.crate && !Object(session.crate)) FreeCrate();
    if (session.crate && session.holder == session.owner)
    {
        if (Taking(FindPlayerPed(0)) != Object(session.crate)) FreeCrate();
    }
    else if (session.crate)
    {
        auto player = CNetworkPlayerManager::GetPlayer(session.holder);
        auto it = inputs.find(session.holder);
        if (!Eligible(player) || it == inputs.end() || GetTickCount() - it->second.at > 1500 ||
            (!it->second.holding && GetTickCount() - liftedAt > 3000)) FreeCrate();
    }
    Follow(); LockCrates();
}
CPedClothesDesc* Clothes()
{
    auto me = FindPlayerPed(0);
    return me && me->m_pPlayerData ? me->m_pPlayerData->m_pPedClothesDesc : nullptr;
}
uint32_t MaskKey() { return CKeyGen::GetUppercaseKey("BALACLAVA"); }
void Dress(bool on)
{
    auto me = FindPlayerPed(0);
    auto clothes = Clothes();
    if (!me || !clothes || !me->m_pRwClump) return;
    if (ownLook && CPools::GetPedRef(me) != dressedPed)
        ownLook = false; // A replacement player has its own saved profile.
    if (on)
    {
        if (ownLook || me->m_nPedFlags.bInVehicle || !me->IsAlive()) return;
        if (clothes->m_anModelKeys[9] == MaskKey()) return;
        ownModel = clothes->m_anModelKeys[9]; ownTexture = clothes->m_anTextureKeys[17];
        dressedPed = CPools::GetPedRef(me); ownLook = true;
        clothes->SetTextureAndModel("BALACLAVA", "BALACLAVA", 17);
    }
    else
    {
        if (!ownLook) return;
        // Do not overwrite a later wardrobe/load change that replaced our mask.
        if (clothes->m_anModelKeys[9] == MaskKey()) clothes->m_anModelKeys[9] = ownModel;
        if (clothes->m_anTextureKeys[17] == MaskKey()) clothes->m_anTextureKeys[17] = ownTexture;
        ownLook = false;
    }
    CClothes::RebuildPlayer(me, false);
    CMissionMirror::LogEventf("home-invasion mask=%d", on);
}
void CleanGuest()
{
    Dress(false);
}
void EndOwner()
{
    if (active && session.epoch && CNetwork::m_bAuthenticated)
    {
        session.active = false; ++session.sequence;
        GetPacketFactory().Send(session);
    }
    Release(); session.crate = 0; session.holder = playerid_t{};
    active = nullptr; inputs.clear();
}
bool Original(CRunningScript* s)
{
    if (!s || !s->m_bIsMission || _strnicmp(s->m_szName, "guns1", 8) ||
        s->m_pBaseIP != reinterpret_cast<uint8_t*>(0xA7A6A0) || !COpCodeSync::IsScriptSynced(s)) return false;
    uint32_t hash = 2166136261u;
    for (uint32_t i = 0; i < 41159; ++i) hash = (hash ^ s->m_pBaseIP[i]) * 16777619u;
    return hash == 0xDA1FBDD4;
}
bool House(CPed* me)
{
    if (!me || me->m_nAreaCode != 8) return false;
    auto pos = me->GetPosition();
    return pos.x > 2750 && pos.x < 2860 && pos.y > -1220 && pos.y < -1100 && pos.z > 980 && pos.z < 1080;
}
bool HouseStage()
{
    auto locals = CTheScripts::LocalVariablesForCurrentMission;
    return locals[51].iParam == 6 && locals[96].iParam == 0;
}
}


void CHomeInvasion::StripMissionLook(CPedClothesDesc& clothes)
{
    auto me = FindPlayerPed(0);
    if (!ownLook || !me || CPools::GetPedRef(me) != dressedPed) return;
    if (clothes.m_anModelKeys[9] == MaskKey()) clothes.m_anModelKeys[9] = ownModel;
    if (clothes.m_anTextureKeys[17] == MaskKey()) clothes.m_anTextureKeys[17] = ownTexture;
}


void CHomeInvasion::OnCommandStart(CRunningScript* s, uint16_t op)
{
    if (s && s->m_bIsMission && op == 0x03A4 && !COpCodeSync::bProcessingNetworkOpcode)
        EndOwner(); // SCRIPT_NAME also runs when the same slot is reused on retry.
    if (Enabled() && s == active && op == 0x0108 &&
        CommandHooks::GetCurrentCommandIP() == s->m_pBaseIP + 0xBD67A - 0xB69A0)
        BeforeObjectDelete(Object(session.crate));
}
void CHomeInvasion::OnCommandExecuted(CRunningScript* s, uint16_t op)
{
    if (Enabled() && s == active && !COpCodeSync::bProcessingNetworkOpcode &&
        CCoopMission::IsScriptAuthority() && session.holder.valid() && session.holder != session.owner)
    {
        const auto ip = CommandHooks::GetCurrentCommandIP();
        if (ip == s->m_pBaseIP + 0xBAA62 - 0xB69A0 || ip == s->m_pBaseIP + 0xBAD13 - 0xB69A0) Follow();
    }
    if (!Enabled() || COpCodeSync::bProcessingNetworkOpcode || !CCoopMission::IsScriptAuthority() ||
        !active || s != active || op != 0x0090 || !HouseStage() ||
        CommandHooks::GetCurrentCommandIP() != s->m_pBaseIP + 0xBAD5A - 0xB69A0) return;
    // Add each guest's unconsumed contribution to the native accumulator, not only its HUD.
    auto& value = CTheScripts::LocalVariablesForCurrentMission[167].fParam;
    for (auto& [id, input] : inputs)
    {
        auto player = CNetworkPlayerManager::GetPlayer(id);
        if (CTheScripts::LocalVariablesForCurrentMission[94].iParam == 1 &&
            GetTickCount() - input.at < 600 && Eligible(player) && House(player->m_pPed))
            value = std::min(value + input.pendingNoise * 0.99f, 1000.0f);
        input.pendingNoise = 0;
    }
    *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[noiseVar]) = static_cast<int>(value);
}
void CHomeInvasion::Process()
{
    auto me = FindPlayerPed(0);
    if (!Enabled() || !me || !me->IsAlive())
    {
        EndOwner(); Release(); CleanGuest();
        if (!CNetwork::m_bAuthenticated) session = P{};
        return;
    }
    const DWORD now = GetTickCount();
    if (CCoopMission::IsScriptAuthority())
    {
        CleanGuest();
        CRunningScript* mission = nullptr;
        for (auto s = CTheScripts::pActiveScripts; s; s = s->m_pNext)
            if (s->m_bIsMission && !_strnicmp(s->m_szName, "guns1", 8)) { mission = s; break; }
        if (mission != active)
        {
            EndOwner();
            if (!Original(mission)) return;
            active = mission;
            session = P{}; session.snapshot = true; session.active = true;
            session.owner = CNetworkPlayerManager::m_localPlayerId;
            session.epoch = ++nextEpoch;
            if (!session.epoch) session.epoch = ++nextEpoch;
            announced = now - 200;
        }
        if (!active) return;
        if (!HouseStage() || CTheScripts::LocalVariablesForCurrentMission[94].iParam != 1)
            for (auto& [id, input] : inputs) input.pendingNoise = 0;
        OwnerCrates();
        if (now - announced >= 200)
        {
            announced = now;
            session.mask = Clothes() && Clothes()->m_anModelKeys[9] == MaskKey();
            session.house = HouseStage() && CTheScripts::LocalVariablesForCurrentMission[94].iParam == 1;
            ++session.sequence;
            GetPacketFactory().Send(session);
        }
        return;
    }
    if (!GuestSession()) { Release(); CleanGuest(); return; }
    Follow();
    Dress(session.mask);
    const bool inside = session.house && House(me);
    // Sample once per game frame; the owner script applies decay to the shared accumulator.
    if (lastFrame != CTimer::m_snTimeInMilliseconds)
    {
        lastFrame = CTimer::m_snTimeInMilliseconds;
        if (inside)
        {
            NativeScope scope;
            float level = 0;
            auto pos = me->GetPosition();
            plugin::Command<Commands::GET_SOUND_LEVEL_AT_COORDS>(-1, pos.x, pos.y, pos.z, &level);
            level = std::isfinite(level) ? level * 1.6f : 0.0f;
            if (level > 20) noiseTotal += static_cast<uint32_t>(std::min(level - 20, 1000.0f) * 1000.0f);
        }
    }
    const bool enterDown = CTestMode::IsGameWindowFocused() && CPad::GetPad(0)->NewState.ButtonTriangle;
    const bool press = enterDown && !wasEnter;
    wasEnter = enterDown;
    if (now - sent >= 100 || press)
    {
        sent = now;
        P input; input.owner = session.owner; input.epoch = session.epoch;
        input.sequence = ++inputSequence; input.noiseTotal = noiseTotal;
        input.crate = session.crate;
        input.holding = session.holder == CNetworkPlayerManager::m_localPlayerId && Held(me) == Object(session.crate);
        input.enter = press;
        if (press && !session.crate && !Held(me) && !me->m_nPedFlags.bInVehicle)
        {
            for (int i = 0; i < 7; ++i)
                if (auto object = Object(session.crates[i]); object && (session.liftable & (1 << i)) &&
                    object->m_nAreaCode == me->m_nAreaCode && (object->GetPosition() - me->GetPosition()).Magnitude() < 1.8f)
                { input.crate = session.crates[i]; input.request = true; break; }
        }
        GetPacketFactory().Send(input);
    }
}
void CHomeInvasion::Receive(const P& p)
{
    if (!Enabled() || !p.epoch || !p.sequence) return;
    auto sender = CNetworkPlayerManager::GetPlayer(p.senderPlayerid);
    if (!Eligible(sender)) return;
    if (p.snapshot)
    {
        if (CCoopMission::IsScriptAuthority() || !Owner(sender) || p.owner != sender->m_playerId ||
            sender->m_nRunningMission != 24 || COpCodeSync::IsLocalMissionRunning()) return;
        if (session.owner == p.owner && (p.epoch < session.epoch ||
            (p.epoch == session.epoch && p.sequence <= session.sequence))) return;
        if (p.owner != session.owner || p.epoch != session.epoch) { Release(); CleanGuest(); noiseTotal = 0; }
        session = p; heard = GetTickCount();
        if (!p.active) { Release(); CleanGuest(); }
    }
    else if (CCoopMission::IsScriptAuthority() && active && session.active && p.owner == session.owner && p.epoch == session.epoch)
    {
        auto& input = inputs[sender->m_playerId];
        if (p.sequence <= input.sequence) return;
        if (GetTickCount() - input.at >= 600) input.pendingNoise = 0;
        const uint32_t delta = p.noiseTotal - input.noiseTotal;
        input.noiseTotal = p.noiseTotal;
        input.sequence = p.sequence; input.at = GetTickCount();
        if (HouseStage() && CTheScripts::LocalVariablesForCurrentMission[94].iParam == 1 && House(sender->m_pPed))
            input.pendingNoise = std::min(input.pendingNoise + std::min(delta / 1000.0f, 1000.0f), 1000.0f);
        else input.pendingNoise = 0;
        if (p.crate == session.crate && session.holder == sender->m_playerId)
        {
            input.holding = p.holding;
            if (p.enter) input.enterAt = GetTickCount();
        }
        if (p.request && !session.crate && !Taking(FindPlayerPed(0)) && HouseStage() &&
            CTheScripts::LocalVariablesForCurrentMission[60].iParam == 0)
        {
            auto object = Object(p.crate);
            bool allowed = false;
            for (int i = 0; i < 7; ++i) if (session.crates[i] == p.crate && (session.liftable & (1 << i))) allowed = true;
            if (allowed && object && object->m_nObjectFlags.bIsLiftable &&
                object->m_nAreaCode == sender->m_pPed->m_nAreaCode &&
                !sender->m_pPed->m_nPedFlags.bInVehicle &&
                (object->GetPosition() - sender->m_pPed->GetPosition()).Magnitude() < 2.5f)
            {
                session.crate = p.crate; session.holder = sender->m_playerId;
                input.holding = true; input.enterAt = 0;
                CMissionMirror::LogEventf("home-invasion grant epoch=%u crate=%u holder=%u", session.epoch, session.crate, session.holder.value());
                Follow(); AnnounceCrate();
            }
        }
    }
}

bool CHomeInvasion::IsCarried(uint32_t id)
{
    return id && (id == appliedCrate || (id == session.crate && session.active && session.holder.valid() &&
        (CCoopMission::IsScriptAuthority() || GuestSession())));
}
void CHomeInvasion::BeforeObjectDelete(CObject* object)
{
    if (!object || object != Object(appliedCrate)) return;
    if (CCoopMission::IsScriptAuthority()) FreeCrate();
    else Release();
}
bool CHomeInvasion::FilterCompare(CRunningScript* s, uint16_t op, bool state, bool& handled)
{
    handled = false;
    if (!Enabled() || COpCodeSync::bProcessingNetworkOpcode || s != active ||
        !CCoopMission::IsScriptAuthority() || !session.crate || !session.holder.valid() ||
        session.holder == session.owner) return state;
    auto player = CNetworkPlayerManager::GetPlayer(session.holder);
    auto input = inputs.find(session.holder);
    if (!Eligible(player) || input == inputs.end() || !input->second.holding ||
        GetTickCount() - input->second.at > 1500) return state;
    auto object = Object(session.crate);
    const auto p = reinterpret_cast<const int*>(ScriptParams);
    const int cj = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[12]);
    if ((op == 0x0737 || op == 0x0475) && p[0] == cj && object && CPools::GetObject(p[1]) == object)
    { handled = true; return true; }
    static const uint8_t truck[] = {0xFF,0x00,0x02,0x0C,0x00,0x03,0x9A,0x00,0x03,0x9B,0x00,0x06,
        0x00,0x00,0xC0,0x41,0x06,0x00,0x00,0xC0,0x3F,0x06,0x00,0x00,0xC0,0x3F,0x06,0x00,0x00,0x00,0x40,0x04,0x00};
    const auto locals = CTheScripts::LocalVariablesForCurrentMission;
    const int index = locals[36].iParam;
    if (index < 0 || index > 6 || locals[60].iParam != 1 ||
        CObjectSync::GetNetworkId(locals[117 + index].iParam) != session.crate) return state;
    const auto ip = CommandHooks::GetCurrentCommandIP();
    if (op == 0x00FF && p[0] == cj && ip == s->m_pBaseIP + 0xBD1DE - 0xB69A0 && !memcmp(ip, truck, sizeof(truck)))
    {
        float f[6]; memcpy(f, p + 1, sizeof(f));
        auto pos = player->m_pPed->GetPosition();
        atTruck = !player->m_pPed->m_nPedFlags.bInVehicle && player->m_pPed->m_nAreaCode == 0 &&
            std::fabs(pos.x - f[0]) <= f[3] && std::fabs(pos.y - f[1]) <= f[4] && std::fabs(pos.z - f[2]) <= f[5];
        handled = true; return atTruck;
    }
    if (op == 0x00E1 && p[0] == 0 && p[1] == 15 && ip == s->m_pBaseIP + 0xBD264 - 0xB69A0)
    {
        handled = true;
        const bool pressed = atTruck && input->second.enterAt && GetTickCount() - input->second.enterAt < 1000;
        atTruck = false;
        if (pressed) input->second.enterAt = 0;
        return pressed;
    }
    return state;
}
