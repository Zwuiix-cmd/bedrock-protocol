#pragma once

#include <string>
#include <string_view>
#include <bedrock/protocol/Packet.hpp>

namespace bedrock::protocol {

template<PacketIds PacketId>
class RawPacket final : public Packet {
public:
    static constexpr PacketIds ID = PacketId;

    [[nodiscard]] std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    [[nodiscard]] PacketIds getId() override {
        return ID;
    }

    void read(ReadOnlyBinaryStream& stream) override {
        const auto remaining = stream.data().substr(stream.position());
        payload.assign(remaining);
        stream.seek(stream.size(), false);
    }

    void write(BinaryStream& stream) override {
        stream.writeBuffer(payload);
    }

private:
    std::string payload;
};

}
