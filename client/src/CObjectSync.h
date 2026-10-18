#pragma once

#include "network/packets/world.h"

// Objects created by the host's coop mission (crates, props, doors, barriers...) only existed on the host.
// The host sends every mission object while a synced mission runs (created/moved/rotated/hidden/removed,
// checked every 100 ms) and the others keep static copies of them.
class CObjectSync
{
public:
    static void Process();
    static void ResendAll();  // host: a player connected
    static void HandleSync(Packets::World::ObjectSync* pPacket);
    static void HandleRemove(Packets::World::ObjectRemove* pPacket);
};
