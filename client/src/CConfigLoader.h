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
		{"cheat-menu-key", "F8"}
	};
	
public:
	static inline const std::string CONFIG_SECTION = "config";
	static inline const std::string CONFIG_FILE_NAME = "coopandreas.ini";

	// experimental: smooth correction of remote vehicle positions instead of hard teleports
	static inline bool ms_bSmoothVehicles = true;
	// experimental: same for players and peds on foot
	static inline bool ms_bSmoothOnFoot = true;

	static void Init();
	static void Save();
};