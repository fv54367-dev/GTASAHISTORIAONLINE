#pragma once

#include "network/ids.h"

class CNetworkPlayer;
class CPlayerPed;
class CVehicle;

namespace CJackSync
{
constexpr uint32_t WARP_SUPPRESS_MS = 3000;

// detects the local player being dragged out of a vehicle by any ped (NPC or another player's ped)
void Process();

void SuppressWarp(playerid_t playerid, uint32_t durationMs = WARP_SUPPRESS_MS);
bool IsWarpSuppressed(playerid_t playerid);

// the local player started pulling a remote player out: tell everyone (the victim leaves its own car)
void NotifyRemoteJacked(CNetworkPlayer* victim, vehicleid_t vehicleid, int seatid, int door);

// the local player is the victim of a remote jacker: play the animation and leave the seat
void ApplyLocalJacked(vehicleid_t vehicleid, int seatid, int door);

// another player is being pulled out here: replay the animation, the position keeps coming from its sync
void PlayRemoteJacked(CPlayerPed* ped, CVehicle* vehicle, int seatid, int door);
}  // namespace CJackSync
