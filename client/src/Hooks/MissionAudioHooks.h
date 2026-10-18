#pragma once
class MissionAudioHooks
{
public:
	static void InjectHooks();

	// not host: dialogue of the host's coop mission (see Packets::Scripts::PlayMissionAudio)
	static void HandleNetworkAudio(uint8_t slot, int audioid, bool preloadOnly);
	static void HandleNetworkClear(uint8_t slot);
};

