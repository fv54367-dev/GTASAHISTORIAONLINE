#pragma once

#include <cstdint>

#define COOPANDREAS_VERSION "0.4.51-alpha"
// Build label: the CI stamps the commit here for each package (AGENTS.md rule 4); local builds keep this value
#define COOPANDREAS_BUILD "2026-11-09.7"
struct Config
{
    static constexpr uint16_t DEFAULT_PORT = 6767;
    static constexpr uint16_t MAX_SERVER_PLAYERS = 8;
    static constexpr uint16_t MAX_SERVER_VEHICLES = 255;
    static constexpr uint16_t MAX_SERVER_PEDS = 255;
    static constexpr uint16_t MAX_NICKNAME_LENGTH = 24;
    static constexpr uint16_t MAX_CHAT_MESSAGE_LENGTH = 128;
    static constexpr uint32_t INTERP_BUFFER_DELAY_MS = 50;

#ifdef COOP_CLIENT
    static constexpr bool IsClient = true;
    static constexpr bool IsServer = false;
#endif
#ifdef COOP_SERVER
    static constexpr bool IsClient = false;
    static constexpr bool IsServer = true;
#endif
};
