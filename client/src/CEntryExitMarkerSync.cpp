#include "stdafx.h"
#include "CEntryExitMarkerSync.h"
#include "CEntryExitManager.h"
#include <CGame.h>

void CEntryExitMarkerSync::Process()
{
    if (!ms_bDeferredAccess)
        return;
    if (!CNetwork::m_bConnected || CLocalPlayer::m_bIsHost)
    {
        ms_bDeferredAccess = false;
        return;
    }
    const CPlayerPed* localPlayer = FindPlayerPed(0);
    if (localPlayer && ((!localPlayer->m_nAreaCode && CGame::currArea == 0) ||
                        !CConfigLoader::ms_bMissionInteriorSafety))
        Receive(ms_lastData);
}

void CEntryExitMarkerSync::Send()
{
    Packets::Scripts::EnExSync packet{};
    packet.bDisabled = CEntryExitManager::ms_bDisabled;
    packet.bBurglary = CEntryExitManager::ms_bBurglaryHousesEnabled;
    packet.count = 0;

    for (auto pEntryExit : CEntryExitManager::mp_poolEntryExits)
    {
        packet.enexes[packet.count].areaId = pEntryExit->m_nArea;
        packet.enexes[packet.count].flags = pEntryExit->m_nFlags;
        packet.enexes[packet.count].rectLeft = static_cast<int16_t>(std::floor(pEntryExit->m_recEntrance.left));
        packet.enexes[packet.count].rectBottom = static_cast<int16_t>(std::floor(pEntryExit->m_recEntrance.bottom));

        packet.count++;
    }

    GetPacketFactory().Send(packet);

#ifdef PACKET_DEBUG_MESSAGES
    CChat::AddMessage("CEntryExitMarkerSync::Send %d %d %d", CEntryExitManager::ms_bDisabled,
        CEntryExitManager::ms_bBurglaryHousesEnabled, packet.count);
#endif
}

void CEntryExitMarkerSync::Receive(const Packets::Scripts::EnExSync& packet)
{
#ifdef PACKET_DEBUG_MESSAGES
    CChat::AddMessage("CEntryExitMarkerSync::Receive %d %d %d", CEntryExitManager::ms_bDisabled,
        CEntryExitManager::ms_bBurglaryHousesEnabled, packet.count);
#endif

    ms_lastData = packet;
    ms_bDeferredAccess = false;
    const CPlayerPed* localPlayer = FindPlayerPed(0);
    const unsigned char area = localPlayer ? localPlayer->m_nAreaCode : 0;
    // gta-reversed EntryExit.h: ENABLE_ACCESS (SWITCH_ENTRY_EXIT) is bit 14.
    CEntryExitManager::ms_bDisabled = packet.bDisabled;
    CEntryExitManager::ms_bBurglaryHousesEnabled = packet.bBurglary;
    for (size_t i = 0; i < packet.count; i++)
    {
        for (auto pEntryExit : CEntryExitManager::mp_poolEntryExits)
        {
            if (static_cast<int16_t>(std::floor(pEntryExit->m_recEntrance.left)) == packet.enexes[i].rectLeft &&
                static_cast<int16_t>(std::floor(pEntryExit->m_recEntrance.bottom)) == packet.enexes[i].rectBottom &&
                pEntryExit->m_nArea == packet.enexes[i].areaId)
            {
                auto flags = packet.enexes[i].flags;
                // A linked exit has the interior on its other endpoint (TransitionStarted).
                const bool occupied = area != 0 && (pEntryExit->m_nArea == area ||
                    (pEntryExit->m_pLink && pEntryExit->m_pLink->m_nArea == area));
                if (CConfigLoader::ms_bMissionInteriorSafety && occupied &&
                    pEntryExit->m_nFlags.bEnableAccess && !flags.bEnableAccess)
                {
                    flags.bEnableAccess = true;
                    ms_bDeferredAccess = true;
                }
                pEntryExit->m_nFlags = flags;
            }
        }
    }
}
