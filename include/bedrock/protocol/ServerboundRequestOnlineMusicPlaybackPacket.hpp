#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <cstdint>
#include <string>

namespace bedrock::protocol {

class ServerboundRequestOnlineMusicPlaybackPacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::ServerboundRequestOnlineMusicPlayback;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return "ServerboundRequestOnlineMusicPlayback";
    }

    std::uint32_t requestId = 0;
    std::string soundEventName;

    void read(ReadOnlyBinaryStream& stream) override {
        requestId = stream.readUnsignedInt().value_or(0);
        soundEventName = stream.readString().value_or("");
    }

    void write(BinaryStream& stream) override {
        stream.writeUnsignedInt(requestId);
        stream.writeString(soundEventName);
    }
};

} // namespace bedrock::protocol
