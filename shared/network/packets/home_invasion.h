#pragma once
#include "network/packet.h"
#include "network/ids.h"

namespace Packets::Scripts
{
class HomeInvasion : public Packet
{
    DEFINE_PACKET_TYPE(HomeInvasion, ePacketType::HOME_INVASION, ePacketChannel::SYNC);
public:
    SenderPlayerId senderPlayerid{};
    playerid_t owner{};
    uint32_t epoch = 0, sequence = 0;
    bool snapshot = false, active = false, mask = false, house = false, loud = false;
    template <typename Stream> bool Serialize(Stream& stream)
    {
        serialize_object(stream, senderPlayerid);
        serialize_playerid(stream, owner);
        serialize_bits(stream, epoch, 32);
        serialize_bits(stream, sequence, 32);
        serialize_bool(stream, snapshot);
        serialize_bool(stream, active);
        serialize_bool(stream, mask);
        serialize_bool(stream, house);
        serialize_bool(stream, loud);
        return true;
    }
};
}
