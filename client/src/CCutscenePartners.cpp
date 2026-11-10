#include "stdafx.h"
#include "CCutscenePartners.h"
#include "SceneCompat/ScenePartner.h"
#include "SceneCompat/SceneMocap.h"
#include "CCoopMission.h"
#include "CMissionMode.h"
#include "CMissionMirror.h"
#include <algorithm>
#include <map>
#include <set>

namespace {
using Snapshot = Packets::Scripts::CutscenePartners;
Snapshot current;
uint32_t lastSend = 0, lastReceive = 0, lastReady = 0, lastSequence = 0;
uint32_t nextSession = 0;
bool prepared = false, running = false, haveSpot = false;
char preparedName[9]{};
std::map<uint32_t,uint32_t> ready;
struct Saved {
    int handle;
    CVector pos;
    unsigned char area;
    bool visible;
    bool dontAcceptLookAts;
};
std::map<playerid_t, Saved> saved;
playerid_t Owner() {
    if (CCoopMission::IsRunning()) return CCoopMission::GetOwnerId();
    if (CCoopMission::IsScriptAuthority()) return CNetworkPlayerManager::m_localPlayerId;
    for (auto p : CNetworkPlayerManager::m_pPlayers) if(p->m_bIsHost) return p->m_playerId;
    return {};
}
bool Eligible() {
    return CConfigLoader::ms_bCutscenePartners && CNetwork::m_bConnected && CNetwork::m_bAuthenticated &&
        !CMissionMode::IsIndividual() && !CCoopMission::IsLocalIndividualMission() && !CCoopMission::HasLocalLeft() &&
        (!CCoopMission::IsActive() || CCoopMission::IsLocalParticipant()) &&
        CTheScripts::OnAMissionFlag && CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] && Owner().valid();
}
bool SameScene(const Snapshot& p) {
    return CCutsceneMgr::ms_running && !_strnicmp(p.scene, CCutsceneMgr::ms_cutsceneName, 8);
}
coop::scene::Spot Spot(const Snapshot& p) {
    coop::scene::Spot s;
    s.ground = {p.ground.x,p.ground.y,p.ground.z}; s.heading = p.heading;
    s.pose = static_cast<coop::scene::Pose>(p.pose); s.act=p.act; s.walk=p.walk;
    s.viaSet=p.viaSet; s.via={p.via.x,p.via.y,p.via.z}; s.seats=p.seats;
    for(int i=0;i<2;++i) s.seat[i]={p.seat[i].x,p.seat[i].y,p.seat[i].z};
    return s;
}
void Store(const coop::scene::Spot& s, float at) {
    current.ground={s.ground.x,s.ground.y,s.ground.z}; current.heading=s.heading;
    current.pose=uint8_t(s.pose); current.act=s.act; current.walk=s.walk; current.at=at;
    current.viaSet=s.viaSet; current.via={s.via.x,s.via.y,s.via.z}; current.seats=s.seats;
    for(int i=0;i<2;++i) current.seat[i]={s.seat[i].x,s.seat[i].y,s.seat[i].z};
}
void Restore() {
    coop::scene::ReleaseAll();
    for(auto& [id,s] : saved) {
        auto p=CNetworkPlayerManager::GetPlayer(id);
        if(!p || !p->m_pPed || CPools::GetPed(s.handle)!=p->m_pPed) continue;
        p->m_pPed->m_nPedFlags.bDontAcceptIKLookAts=s.dontAcceptLookAts;
        p->m_pPed->m_nAreaCode=s.area;
        p->m_pPed->m_bIsVisible=s.visible;
        CWorld::Remove(p->m_pPed);
        p->m_pPed->SetPosn(s.pos);
        CWorld::Add(p->m_pPed);
        p->m_pPed->UpdateRwMatrix(); p->m_pPed->UpdateRwFrame();
    }
    saved.clear(); haveSpot=false;
}
void Send() {
    ++current.sequence; current.sender=CNetworkPlayerManager::m_localPlayerId; current.kind=0;
    GetPacketFactory().Send(current);
    lastSend=GetTickCount();
}
void SendReady() {
    if (!current.session || !SameScene(current) || GetTickCount()-lastReady<250) return;
    Snapshot p=current; p.kind=1; p.sender=CNetworkPlayerManager::m_localPlayerId;
    GetPacketFactory().Send(p); lastReady=GetTickCount();
}
}

// gta-reversed app_game.cpp Idle: before visibility enumeration, with the frame's camera.
static void __cdecl ConstructRenderListWithPartners() {
    CCutscenePartners::Render();
    plugin::Call<0x5556E0>();
}

void CCutscenePartners::Init() {
    const unsigned char expected[] = {0xE8,0xE2,0x6C,0x01,0x00};
    if(!memcmp(reinterpret_cast<void*>(0x53E9F9),expected,sizeof expected))
        patch::RedirectCall(0x53E9F9,ConstructRenderListWithPartners);
    else CMissionMirror::LogEvent("cutscene-partners render call differs; hook disabled");
}

bool CCutscenePartners::ControlsPed(CPed* ped) {
    if (!ped || !Eligible() || !running || !SameScene(current)) return false;
    for (const auto& [id, state] : saved)
        if (CPools::GetPed(state.handle)==ped) return true;
    return false;
}

void CCutscenePartners::Reset() {
    Restore(); current=Snapshot{}; ready.clear(); prepared=false; running=false;
    preparedName[0]=0; lastSequence=lastReceive=lastReady=0;
}

void CCutscenePartners::Process() {
    // Start extraction before a mission; load only below the temporary cutscene block.
    if(CConfigLoader::ms_bCutscenePartners && CNetwork::m_bAuthenticated) coop::scene::ProcessMocap();
    if (!Eligible()) { if(prepared || running || current.session) Reset(); return; }
    if(current.owner.valid() && current.owner!=Owner()) Reset();
    const bool loaded=CCutsceneMgr::ms_cutsceneLoadStatus != 0 && CCutsceneMgr::ms_cutsceneName[0];
    if(loaded && (!prepared || _strnicmp(preparedName,CCutsceneMgr::ms_cutsceneName,8))) {
        if(prepared && _strnicmp(preparedName,CCutsceneMgr::ms_cutsceneName,8)) Reset();
        Restore(); prepared=true; strncpy_s(preparedName,CCutsceneMgr::ms_cutsceneName,8);
        coop::scene::Prepare(preparedName);
    }
    if(!CCutsceneMgr::ms_running) {
        if(running) {
            if(CCoopMission::IsScriptAuthority() && current.session) { current.active=false; Send(); }
            Reset();
        } else if(!loaded && prepared) Reset();
        return;
    }
    if(!running) {
        running=true;
        if(CCoopMission::IsScriptAuthority()) {
            current=Snapshot{}; current.owner=Owner(); current.session=++nextSession;
            if(!current.session) current.session=++nextSession;
            strncpy_s(current.scene,CCutsceneMgr::ms_cutsceneName,8); Send();
        }
    }
    if(!CCoopMission::IsScriptAuthority()) {
        auto authority=CNetworkPlayerManager::GetPlayer(Owner());
        if(!authority || authority->m_bDead || !CCoopMission::ShouldIncludeNetworkPlayer(authority)) { Reset(); return; }
        SendReady();
        if(lastReceive && GetTickCount()-lastReceive>2000) { Restore(); current=Snapshot{}; }
    }
}

void CCutscenePartners::Render() {
    if(!Eligible() || !CCutsceneMgr::ms_running || !running) return;
    if(CCoopMission::IsScriptAuthority()) {
        coop::scene::Analyse();
        coop::scene::Spot s; float at;
        bool changed=coop::scene::TakeDecision(s,at);
        if(changed) { Store(s,at); ++current.shot; haveSpot=true; }
        playerid_t ids[3]{}; int count=0;
        for(auto p:CNetworkPlayerManager::m_pPlayers)
            if(p->m_pPed && !p->m_bDead && CCoopMission::ShouldIncludeNetworkPlayer(p) &&
                ready.count(p->m_playerId.value()) && GetTickCount()-ready[p->m_playerId.value()]<1500 && count<3) ids[count++]=p->m_playerId;
        std::sort(ids,ids+count);
        bool rosterChanged=count!=current.count;
        for(int i=0;i<count;++i) rosterChanged |= ids[i]!=current.partners[i];
        if(rosterChanged && !saved.empty()) Restore();
        current.count=uint8_t(count);
        for(int i=0;i<count;++i) current.partners[i]=ids[i];
        if(changed || rosterChanged || GetTickCount()-lastSend>=250) Send();
        if(!haveSpot) return;
    } else {
        if(!current.session || !current.active || !SameScene(current) || !haveSpot) return;
        coop::scene::Follow();
    }
    coop::scene::Spot s;
    if(!coop::scene::CurrentSpot(s)) {
        coop::scene::Spot hidden; hidden.pose=coop::scene::POSE_HIDDEN;
        for(auto& [id,state]:saved) {
            auto p=CNetworkPlayerManager::GetPlayer(id);
            if(p && p->m_pPed && CPools::GetPed(state.handle)==p->m_pPed)
                coop::scene::Hold(reinterpret_cast<scene_game::CPed*>(p->m_pPed),hidden);
        }
        return;
    }
    // T48 keeps the viewer's own CJ: in that viewer's extra slot, show the owner instead.
    std::set<playerid_t> included;
    for(int rank=0;rank<current.count;++rank) {
        auto id=current.partners[rank];
        if(id==CNetworkPlayerManager::m_localPlayerId) id=current.owner;
        auto p=CNetworkPlayerManager::GetPlayer(id);
        if(!p || !p->m_pPed || p->m_bDead || !CCoopMission::ShouldIncludeNetworkPlayer(p)) continue;
        included.insert(id);
        auto ped=p->m_pPed;
        if(saved.count(id) && CPools::GetPed(saved.at(id).handle)!=ped) { Restore(); return; }
        if(!saved.count(id)) saved.emplace(id,Saved{CPools::GetPedRef(ped),ped->GetPosition(),ped->m_nAreaCode,bool(ped->m_bIsVisible),bool(ped->m_nPedFlags.bDontAcceptIKLookAts)});
        ped->m_nPedFlags.bDontAcceptIKLookAts=true;
        if (auto local = FindPlayerPed(0)) ped->m_nAreaCode=local->m_nAreaCode;
        else { Restore(); return; }
        coop::scene::Hold(reinterpret_cast<scene_game::CPed*>(ped),coop::scene::ForRank(s,rank));
    }
    for(auto& [id,state]:saved) if(!included.count(id)) { Restore(); break; }
}

void CCutscenePartners::HandlePacket(const Snapshot& p) {
    if(!Eligible() || p.owner!=Owner() || p.scene[8]) return;
    if(p.kind==1) {
        if(!CCoopMission::IsScriptAuthority() || p.session!=current.session || !SameScene(p)) return;
        auto player=CNetworkPlayerManager::GetPlayer(p.sender);
        if(player && player->m_pPed && !player->m_bDead && CCoopMission::ShouldIncludeNetworkPlayer(player))
            {
            auto local=FindPlayerPed(0);
            // Readiness is accepted near the owner, before Hold moves this remote copy.
            if(ready.count(p.sender.value()) || (local && local->m_nAreaCode==player->m_pPed->m_nAreaCode &&
                (local->GetPosition()-player->m_pPed->GetPosition()).Magnitude()<120.0f))
                ready[p.sender.value()]=GetTickCount();
        }
        return;
    }
    if(CCoopMission::IsScriptAuthority() || p.sender!=p.owner || !SameScene(p)) return;
    if(current.session && p.session<current.session) return;
    if(p.session==current.session && p.sequence<=lastSequence) return;
    if(p.session!=current.session) { Restore(); lastSequence=0; }
    const bool newShot=!haveSpot || p.shot!=current.shot;
    current=p; lastReceive=GetTickCount(); lastSequence=p.sequence;
    if(!p.active) { Reset(); return; }
    bool member=false;
    for(int i=0;i<p.count;++i) member |= p.partners[i]==CNetworkPlayerManager::m_localPlayerId;
    if(!member) { Restore(); return; }
    if(!p.shot) return;
    if(newShot) coop::scene::FollowSpot(Spot(p),p.at);
    haveSpot=true;
}
