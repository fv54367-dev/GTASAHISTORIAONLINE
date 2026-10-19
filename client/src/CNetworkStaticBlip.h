#pragma once

class CNetworkStaticBlip
{
public:
	//static inline std::vector<SMissionMarker> ms_vMissionMarkers;
	static inline bool ms_bNeedToSendAfterThisFrame = true;

	// blips created by a mission script (`CRadar::ms_RadarTrace` index): they belong to one player's mission, so the
	// host does not send them in the world snapshot and a received snapshot does not clear them (see RadarHooks)
	static inline bool ms_abMissionBlip[MAX_RADAR_TRACES] = {};

	static void Create(const Packets::Blips::StaticBlipsSnapshot& packet);
	static void Send();

	static inline void MarkMissionBlip(int index, bool mission)
	{
		if (index >= 0 && index < MAX_RADAR_TRACES)
			ms_abMissionBlip[index] = mission;
	}

	static inline bool IsMissionBlip(int index)
	{
		return index >= 0 && index < MAX_RADAR_TRACES && ms_abMissionBlip[index];
	}

	static inline bool IsAllowedSyncingRadarSprite(eRadarSprite sprite)
	{
		return sprite == 0 || sprite == 1 || (sprite >= 5 && sprite <= 40) || (sprite >= 42 && sprite <= 55) || (sprite >= 58 && sprite <= 63);
	}
};

