#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/inventory/VirtualContainerCloseCause.hpp>
#include <bedrock/protocol/types/inventory/VirtualContainerCloseKind.hpp>
#include <cstdint>
#include <stdexcept>

namespace bedrock::protocol {

class VirtualContainerClosePacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::VirtualContainerClose;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    std::uint64_t sessionId = 0;
    VirtualContainerCloseKind kind = VirtualContainerCloseKind::Request;
    VirtualContainerCloseCause cause = VirtualContainerCloseCause::Unknown;

    void read(ReadOnlyBinaryStream& stream) override {
        sessionId = stream.readUnsignedVarLong().value_or(0);
        const auto rawKind = stream.readUnsignedByte().value_or(0);
        const auto rawCause = stream.readUnsignedByte().value_or(0);
        if (sessionId == 0 ||
            rawKind > static_cast<std::uint8_t>(VirtualContainerCloseKind::Confirmed) ||
            rawCause > static_cast<std::uint8_t>(VirtualContainerCloseCause::UICancelled)) {
            stream.markOverflowed();
            return;
        }
        kind = static_cast<VirtualContainerCloseKind>(rawKind);
        cause = static_cast<VirtualContainerCloseCause>(rawCause);
    }

    void write(BinaryStream& stream) override {
        if (sessionId == 0 ||
            kind > VirtualContainerCloseKind::Confirmed ||
            cause > VirtualContainerCloseCause::UICancelled) {
            throw std::invalid_argument("Invalid virtual container close");
        }
        stream.writeUnsignedVarLong(sessionId);
        stream.writeUnsignedByte(kind);
        stream.writeUnsignedByte(cause);
    }
};

} // namespace bedrock::protocol
