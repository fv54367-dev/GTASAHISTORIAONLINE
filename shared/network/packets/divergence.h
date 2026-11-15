#pragma once

#include "network/packet.h"
#include "network/packet_types.h"
#include "network/serializable_types.h"
#include "serialize.h"

// NOLINTBEGIN(readability-simplify-boolean-expr)

// divergence-check (PLAN_COOP F9): every client sends, once per server-time slot, what it has of each network vehicle
// and ped (its own and its copies), coarse. The server compares each copy with the report of the entity's syncer in
// the same slot and writes where they part (server logs\divergence.log). Client -> server only.
namespace Packets::Divergence
{
constexpr uint32_t SLOT_MS = 500;  // one report per client every slot of server time

constexpr uint8_t KIND_VEHICLE = 1;
constexpr uint8_t KIND_PED = 2;

constexpr uint8_t FLAG_EXISTS = 1 << 0;      // the game entity is there (not only the network record)
constexpr uint8_t FLAG_SYNCING = 1 << 1;     // this game is its syncer
constexpr uint8_t FLAG_DEAD = 1 << 2;        // ped dead / vehicle wrecked
constexpr uint8_t FLAG_IN_VEHICLE = 1 << 3;  // ped in a vehicle
constexpr uint8_t FLAG_COUNT = 4;

struct DivergenceEntry
{
    uint64_t id = 0;  // packed pedid_t / vehicleid_t
    uint8_t kind = KIND_VEHICLE;
    uint8_t flags = 0;
    int16_t x = 0, y = 0, z = 0;  // metres, rounded
    uint8_t health = 0;           // vehicles health / 4, peds health, clamped to 255
    uint8_t speed = 0;            // m/s, clamped to 255

    template <typename Stream>
    bool Serialize(Stream& stream)
    {
        serialize_uint64(stream, id);
        serialize_int(stream, kind, KIND_VEHICLE, KIND_PED);
        serialize_bits(stream, flags, FLAG_COUNT);
        serialize_int(stream, x, -32768, 32767);
        serialize_int(stream, y, -32768, 32767);
        serialize_int(stream, z, -32768, 32767);
        serialize_uint8(stream, health);
        serialize_uint8(stream, speed);
        return true;
    }
};

class DivergenceReport : public Packet
{
    DEFINE_PACKET_TYPE(DivergenceReport, ePacketType::DIVERGENCE_REPORT, ePacketChannel::EVENT);

public:
    static constexpr int MAX_ENTRIES = 64;

    uint32_t slot = 0;  // g_serverTime / SLOT_MS when it was taken
    uint8_t part = 0;
    bool last = false;  // the last part of this slot
    int count = 0;
    DivergenceEntry entries[MAX_ENTRIES]{};

private:
    template <typename Stream>
    bool Serialize(Stream& stream)
    {
        if (Stream::IsWriting && (count < 0 || count > MAX_ENTRIES))
            return false;
        serialize_uint32(stream, slot);
        serialize_uint8(stream, part);
        serialize_bool(stream, last);
        serialize_int(stream, count, 0, MAX_ENTRIES);
        for (int i = 0; i < count; i++)
            serialize_object(stream, entries[i]);
        return true;
    }

public:
    std::string ToString() const override
    {
        char text[48];
        snprintf(text, sizeof(text), "slot %u part %u%s, %d entries", slot, part, last ? " last" : "", count);
        return text;
    }
};
}  // namespace Packets::Divergence

// NOLINTEND(readability-simplify-boolean-expr)
