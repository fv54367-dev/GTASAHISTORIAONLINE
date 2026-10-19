#pragma once

#include <string>
#include <unordered_map>

#include "config.h"

class CConfigManager
{
public:
    inline static INIReader* ms_pReader = nullptr;
    inline static std::string ms_sConfigPath = "server-config.ini";

    inline static const std::unordered_map<std::string, uint16_t> ms_umDefaultConfig = {
        {"port", Config::DEFAULT_PORT}, {"maxplayers", Config::MAX_SERVER_PLAYERS}, {"persistence", 1},
        {"handover", 1}};

    static void Init();
    static bool HasConfigExists();
    static void CreateConfig();
    static uint16_t GetConfigPort();
    static uint16_t GetConfigMaxPlayers();
    // keep each player's state (money, weapons, stats, clothes, health, position) between sessions
    static bool GetConfigPersistence();
    // shown in the launcher's server list
    static std::string GetConfigName();
    // test mode: relay the test chat commands (/traer, /caminar) between players. Default 0
    static bool GetConfigTestCommands();
    // lag simulator for outgoing packets (0 = off): fixed delay, random +/- jitter, and loss of unreliable packets
    static uint32_t GetConfigSimLatencyMs();
    static uint32_t GetConfigSimJitterMs();
    static uint32_t GetConfigSimLossPercent();
    // B1: when a player culls an ambient ped/vehicle, try to hand it to a nearby player instead of deleting it
    static bool GetConfigHandover();
    static uint32_t GetConfigHandoverPedRadius();
    static uint32_t GetConfigHandoverVehicleRadius();
};