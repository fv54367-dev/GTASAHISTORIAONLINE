#include "stdafx.h"
#include "CCommandsForAllNetworkPlayers.h"
#include "COpCodeSync.h"
#include <CCoopMission.h>

template <typename PacketT, typename Fill>
static void SendToEveryNetworkPlayer(CRunningScript* script, Fill fill)
{
    // only the coop owner's missions: not a mission the local player runs alone (not the authority, or a side mission
    // the authority chose to play individually, whose script isn't synced)
    if (!CCoopMission::IsScriptAuthority() || !COpCodeSync::IsScriptSynced(script))
        return;

    for (auto pNetworkPlayer : CNetworkPlayerManager::m_pPlayers)
    {
        if (!CCoopMission::ShouldIncludeNetworkPlayer(pNetworkPlayer))
            continue;

        PacketT packet{};
        packet.forWhoPlayerId = pNetworkPlayer->m_playerId;
        fill(packet);
        GetPacketFactory().Send(packet);
    }
}

void CCommandUpdateCheckpointForAllNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(6);
    CVector position = *(CVector*)&ScriptParams[0];
    CVector radius = *(CVector*)&ScriptParams[3];
    SendToEveryNetworkPlayer<Packets::Blips::UpdateCheckpoint>(script, [&](auto& packet)
    {
        packet.position = position;
        packet.radius = radius;
    });
}

void CCommandRemoveCheckpointForAllNetworkPlayers::Process(CRunningScript* script)
{
    SendToEveryNetworkPlayer<Packets::Blips::RemoveCheckpoint>(script, [](auto&) {});
}

static void UpdateEntityBlip(CRunningScript* script, CEntity* pEntity, int friendly, int display, int color, int scale)
{
    if (!pEntity)
        return;

    SendToEveryNetworkPlayer<Packets::Blips::UpdateEntityBlip>(script, [&](auto& packet)
    {
        packet.entity.SetEntity(pEntity);
        packet.isFriendly = friendly != 0;
        packet.display = static_cast<eBlipDisplay>(display);
        packet.color = static_cast<eBlipColour>(color);
        packet.scale = scale;
    });
}

static void RemoveEntityBlip(CRunningScript* script, CEntity* pEntity)
{
    if (!pEntity)
        return;

    SendToEveryNetworkPlayer<Packets::Blips::RemoveEntityBlip>(script, [&](auto& packet) { packet.entity.SetEntity(pEntity); });
}

// char, isFriendly, display, color, scale
void CCommandUpdateCharBlipForAllNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(5);
    UpdateEntityBlip(script, CPools::GetPed(ScriptParams[0]), ScriptParams[1], ScriptParams[2], ScriptParams[3], ScriptParams[4]);
}

void CCommandRemoveCharBlipForAllNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(1);
    RemoveEntityBlip(script, CPools::GetPed(ScriptParams[0]));
}

// car, isFriendly, display, color, scale
void CCommandUpdateCarBlipForAllNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(5);
    UpdateEntityBlip(script, CPools::GetVehicle(ScriptParams[0]), ScriptParams[1], ScriptParams[2], ScriptParams[3], ScriptParams[4]);
}

void CCommandRemoveCarBlipForAllNetworkPlayers::Process(CRunningScript* script)
{
    script->CollectParameters(1);
    RemoveEntityBlip(script, CPools::GetVehicle(ScriptParams[0]));
}

void CCommandClearAllEntityBlipsForAllNetworkPlayers::Process(CRunningScript* script)
{
    SendToEveryNetworkPlayer<Packets::Blips::ClearEntityBlips>(script, [](auto&) {});
}
