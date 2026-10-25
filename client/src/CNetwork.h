#pragma once
#include "CNetworkThread.h"
#include "network/packet.h"
#include <cstddef>
#include <atomic>

class CNetwork
{
public:
    inline static ENetHost* m_pENetHost = nullptr;
    inline static ENetPeer* m_pPeer = nullptr;
    inline static std::atomic<bool> m_bConnected = false;
    inline static std::atomic<bool> m_bAuthenticated = false;
    // auto-reconnect: the connection dropped and the thread is retrying (used to avoid the "disconnected" line)
    inline static std::atomic<bool> m_bAutoReconnecting = false;
    // auto-reconnect: the game thread must drop the entities of the dead session before the new handshake
    inline static std::atomic<bool> m_bSessionResetPending = false;
    // a new id per established connection; the handshake records the session it authenticated
    inline static std::atomic<uint32_t> m_nSessionId = 0;
    inline static uint32_t m_nAuthenticatedSessionId = 0;
    inline static char m_IpAddress[128 + 1]{};
    inline static unsigned short m_nPort = Config::DEFAULT_PORT;
    inline static std::atomic<uint32_t> ms_nBytesReceivedThisSecond = 0;
    inline static std::atomic<uint32_t> ms_nBytesReceivedThisSecondCounter = 0;
    inline static std::atomic<uint32_t> ms_nBytesSentThisSecond = 0;
    inline static std::atomic<uint32_t> ms_nBytesSentThisSecondCounter = 0;
    inline static CNetworkThread m_networkThread;

    static void Start();
    static DWORD WINAPI InitAsync(LPVOID);
    static void Disconnect();
    // drops the entities of the ended session (the ones the client mirrored from the server) before a reconnect
    static void ResetSessionState();
    static void ProcessReceive();
    static void ProcessSend();
    static void SendPacket(
        const uint8_t* data, int dataSize, ePacketChannel packetChannel, ePacketReliability packetReliability);

    static bool IsValidIP(const char* ip)
    {
        ENetAddress temp;
        return enet_address_set_host_ip(&temp, ip) >= 0;
    }

    static bool IsHandshakePending() { return m_bHandshakePending; }
    static uint32_t GetSentCount() { return m_nSentPackets; }
    static uint32_t GetReceivedCount() { return m_nReceivedPackets; }
    static uint32_t GetRTT() { return m_nRTT; }
    static uint32_t GetRTTVariance() { return m_nRTTVariance; }
    static uint32_t GetDroppedCount() { return m_nDroppedPackets; }
    static float GetDroppedRatio() { return m_nPacketLoss * 100.0f / 65536.0f; }

private:
    inline static std::atomic<bool> m_bHandshakePending = false;
    inline static std::atomic<uint32_t> m_nSentPackets = 0;
    inline static std::atomic<uint32_t> m_nReceivedPackets = 0;
    inline static std::atomic<uint32_t> m_nRTT = 0;
    inline static std::atomic<uint32_t> m_nRTTVariance = 0;
    inline static std::atomic<uint32_t> m_nDroppedPackets = 0;
    inline static std::atomic<uint32_t> m_nPacketLoss = 0;
};
