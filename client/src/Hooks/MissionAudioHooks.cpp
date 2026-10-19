#include "stdafx.h"
#include "MissionAudioHooks.h"
#include "COpCodeSync.h"
#include <CCoopMission.h>

static int aiLoadedAudioId[4];
static int aiNetworkPreloadedAudioId[4] = {-1, -1, -1, -1};

// only the dialogues of the coop mission and of the phone calls of the host go to the others,
// not the ones of a mission the host plays alone
static bool ShouldSendMissionAudio()
{
	return CCoopMission::IsScriptAuthority() && CNetwork::m_bAuthenticated &&
		(COpCodeSync::IsSyncedMissionRunning() || COpCodeSync::IsLocalPlayerOnPhone());
}

void __fastcall CAudioEngine__PreloadMissionAudio_Hook(CAudioEngine* This, SKIP_EDX, uint8_t slot, int audioid)
{
	plugin::CallMethod<0x507290>(This, slot, audioid);

	if (CCoopMission::IsScriptAuthority() && slot < 4)
	{
		aiLoadedAudioId[slot] = audioid;

		// the others start loading it now, so it is ready when the host plays it
		if (ShouldSendMissionAudio())
		{
			Packets::Scripts::PlayMissionAudio packet{};
			packet.audioid = audioid;
			packet.slotid = slot;
			packet.preloadOnly = true;
			GetPacketFactory().Send(packet);
		}
	}
}

void __fastcall CAudioEngine__PlayLoadedMissionAudio_Hook(CAudioEngine* This, SKIP_EDX, uint8_t slot)
{
	plugin::CallMethod<0x5072B0>(This, slot);

	if (slot < 4 && ShouldSendMissionAudio())
	{
		Packets::Scripts::PlayMissionAudio packet{};
		packet.audioid = aiLoadedAudioId[slot];
		packet.slotid = slot;
		GetPacketFactory().Send(packet);
	}
}

void MissionAudioHooks::HandleNetworkAudio(uint8_t slot, int audioid, bool preloadOnly)
{
	if (CCoopMission::IsScriptAuthority() || slot >= 4)
		return;

	if (preloadOnly)
	{
		plugin::CallMethod<0x507290>(&AudioEngine, slot, audioid); // CAudioEngine__PreloadMissionAudio
		aiNetworkPreloadedAudioId[slot] = audioid;
		COpCodeSync::ms_abLoadingMissionAudio[slot] = false;
		return;
	}

	// not preloaded yet (or replaced): load it now, it plays as soon as it is loaded
	if (aiNetworkPreloadedAudioId[slot] != audioid)
	{
		plugin::CallMethod<0x507290>(&AudioEngine, slot, audioid); // CAudioEngine__PreloadMissionAudio
	}
	aiNetworkPreloadedAudioId[slot] = -1;
	COpCodeSync::ms_abLoadingMissionAudio[slot] = true;
}

void MissionAudioHooks::HandleNetworkClear(uint8_t slot)
{
	if (slot >= 4)
		return;

	aiNetworkPreloadedAudioId[slot] = -1;
	COpCodeSync::ms_abLoadingMissionAudio[slot] = false;
}

void MissionAudioHooks::InjectHooks()
{
	patch::RedirectCall(0x4851BB, CAudioEngine__PreloadMissionAudio_Hook);
	patch::RedirectCall(0x48521C, CAudioEngine__PlayLoadedMissionAudio_Hook);
}
