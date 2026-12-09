#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/inventory/NetworkItemStack.hpp>
#include <cstdint>
#include <string>
#include <vector>

namespace bedrock::protocol {

class VirtualContainerOpenPacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::VirtualContainerOpen;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    std::uint8_t containerId = 0;
    std::uint64_t sessionId = 0;
    std::string title;
    std::vector<NetworkItemStack> slots;

    void read(ReadOnlyBinaryStream& stream) override {
        containerId = stream.readUnsignedByte().value_or(0);
        sessionId = stream.readUnsignedVarLong().value_or(0);
        title = stream.readString().value_or("");
        slots = stream.readList([&]() {
            return stream.readValue<NetworkItemStack>();
        });
    }

    void write(BinaryStream& stream) override {
        stream.writeUnsignedByte(containerId);
        stream.writeUnsignedVarLong(sessionId);
        stream.writeString(title);
        stream.writeList(slots, [&](const NetworkItemStack& slot) {
            slot.write(stream);
        });
    }
};

} // namespace bedrock::protocol
