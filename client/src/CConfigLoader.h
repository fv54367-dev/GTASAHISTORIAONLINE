#pragma once

class CConfigLoader
{
private:
	static void BuildPath();
	static void BuildDefaultConfig();
	static void SetDirMyDocuments_Hook();
	static void EnsureCreated();
	static void Load();

	static inline std::string ms_sDataPath = "";

	static inline std::unordered_map<std::string, std::string> ms_umDefaultConfig =
	{
		{"nickname", ""},
		{"ip", ""},
		{"port", std::to_string(Config::DEFAULT_PORT)},
		{"report-crashlogs", "false"},
		{"smooth-vehicles", "true"},
		{"smooth-onfoot", "true"},
		{"settings-version", "1"},
		{"cheat-menu-key", "F8"},
		{"high-sync-rate", "true"},
		{"adaptive-jitter-buffer", "true"},
		{"npc-distance-rate", "true"},
		{"precise-timers", "true"},
		{"camera-mirror", "true"},
		{"npc-task-sync", "true"},
		{"handover", "true"}
	};
	
public:
	static inline const std::string CONFIG_SECTION = "config";
	static inline const std::string CONFIG_FILE_NAME = "coopandreas.ini";

	// experimental: smooth correction of remote vehicle positions instead of hard teleports
	static inline bool ms_bSmoothVehicles = true;
	// experimental: same for players and peds on foot
	static inline bool ms_bSmoothOnFoot = true;
	// own vehicle sent at ~35 Hz while moving instead of 20 Hz
	static inline bool ms_bHighSyncRate = true;
	// the delay applied to received packets follows the measured network jitter instead of a fixed 50 ms
	static inline bool ms_bAdaptiveJitterBuffer = true;
	// peds hosted by us far from every other player are sent less often
	static inline bool ms_bNpcDistanceRate = true;
	// sync timers with QueryPerformanceCounter instead of GetTickCount (~15.6 ms steps)
	static inline bool ms_bPreciseTimers = true;
	// clients mirror the host's script camera during the scenes of a synced mission
	static inline bool ms_bCameraMirror = true;
	// NPC root tasks and the animations that the position sync can't reproduce (falls, cower, phone, sitting...)
	static inline bool ms_bNpcTaskSync = true;
	// ambient peds/vehicles the game removes are handed over to another client (B2) instead of being deleted for
	// everyone; with it off the game removal keeps sending PED_REMOVE/VEHICLE_REMOVE as before
	static inline bool ms_bHandover = true;

	// sync clock, see ms_bPreciseTimers
	static uint32_t GetSyncTime();

	static void Init();
	static void Save();
};