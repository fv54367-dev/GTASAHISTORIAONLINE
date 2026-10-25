#include "stdafx.h"
#include "CMirrorBlips.h"
#include "CCommandUpdateActorBlipForNetworkPlayer.h"

void CCommandUpdateActorBlipForNetworkPlayer::Process(CRunningScript* script)
{
	script->CollectParameters(6);
	// the mission mirror layer sends the authority's blips as they are (CMirrorBlips): nothing to send here
	if (CMirrorBlips::MutesCoopBlipCommands())
		return;

	Packets::Blips::UpdateEntityBlip packet{};
	auto networkPlayer = CNetworkPlayerManager::GetPlayer(CPools::GetPed(ScriptParams[0]));
	if (!networkPlayer)
		return;
	packet.forWhoPlayerId = networkPlayer->m_playerId;
	packet.entity.SetEntity(CPools::GetPed(ScriptParams[1]));
	packet.isFriendly = ScriptParams[2] != 0;
	packet.display = static_cast<eBlipDisplay>(ScriptParams[3]);
	packet.color = static_cast<eBlipColour>(ScriptParams[4]);
	packet.scale = ScriptParams[5];
	//CChat::AddMessage("%d, %d", packet.color, ScriptParams[4]);

	GetPacketFactory().Send(packet);
}
