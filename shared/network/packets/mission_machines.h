#pragma once
#include "network/packet.h"
#include "network/ids.h"

namespace Packets::Scripts
{
// T67: the machine of the running mission that the guests get a seat of (the authority's turret or RC toy).
// Sent by the script authority while the mission runs, on change and as a heartbeat every 2 s (a guest drops
// the phase 5 s after the last one). kind NONE turns it off.
class MachinePhase : public Packet
{
    DEFINE_PACKET_TYPE(MachinePhase, ePacketType::MACHINE_PHASE, ePacketChannel::SCRIPT);

public:
    enum : uint8_t
    {
        NONE = 0,
        TURRET,     // ZERO1 "Air Raid": the owner's minigun turret on Zero's roof (its invisible base object)
        RC_BARON,   // ZERO2 "Supply Lines...": the owner's RC Baron, given on Zero's roof
        RC_GOBLIN,  // ZERO4 "New Model Army" (defined for later work: not emitted yet, the table is an interior)
    };
    SenderPlayerId senderPlayerid{};
    playerid_t owner{};  // filled by the server: the script authority
    uint8_t kind = NONE;
    CVector pos{};      // where the guest's machine of its own goes (roof / beside the turret)
    float heading = 0;  // how the owner's machine faces
    uint8_t area = 0;   // the area the machine lives in (0: the street, 10: the war table)

    template <typename Stream> bool Serialize(Stream& stream)
    {
        serialize_object(stream, senderPlayerid);
        serialize_playerid(stream, owner);
        serialize_int(stream, kind, 0, 3);
        serialize_vector(stream, pos);
        serialize_float(stream, heading);
        serialize_int(stream, area, 0, 255);
        return kind <= RC_GOBLIN && std::isfinite(heading) && std::isfinite(pos.x) && std::isfinite(pos.y) &&
            std::isfinite(pos.z);
    }
};

// T67: what a guest's own machine did to the owner's shared mission vehicles (his minigun hollowed a plane of
// "Air Raid", a van of "Supply Lines..."). The guest reports the copy's health after his hits; the authority
// applies the difference to his own vehicle with the game's own CVehicle::InflictDamage, so the mission counts
// it natively, once. Rate-limited by the guest (150 ms per vehicle), health only goes down.
class GuestMachineDamage : public Packet
{
    DEFINE_PACKET_TYPE(GuestMachineDamage, ePacketType::GUEST_MACHINE_DAMAGE, ePacketChannel::SCRIPT);

public:
    SenderPlayerId senderPlayerid{};
    vehicleid_t vehicleid{};  // the shared mission vehicle the guest's copy stands for
    float health = 0;         // the guest's copy health after his hits (0: blown up)
    uint8_t weapon = 38;      // eWeaponType of the hits (the machines' guns are the minigun class)
    CVector pos{};            // where the last hit landed

    template <typename Stream> bool Serialize(Stream& stream)
    {
        serialize_object(stream, senderPlayerid);
        serialize_vehicleid(stream, vehicleid);
        serialize_float(stream, health);
        serialize_int(stream, weapon, 0, 64);
        serialize_vector(stream, pos);
        return std::isfinite(health) && health >= 0.0f && health <= 100000.0f && std::isfinite(pos.x) &&
            std::isfinite(pos.y) && std::isfinite(pos.z);
    }
};
}  // namespace Packets::Scripts
