#pragma once

#include <cstdint>
#include <bedrock/protocol/PacketIds.hpp>

namespace bedrock::protocol {

struct PacketHeader {
    PacketIds id;
    std::uint8_t senderSubClient;
    std::uint8_t targetSubClient;
};

[[nodiscard]] constexpr PacketHeader decodePacketHeader(std::uint32_t value) noexcept {
    return {
        static_cast<PacketIds>(value & 0x3FF),
        static_cast<std::uint8_t>((value >> 10) & 0x3),
        static_cast<std::uint8_t>((value >> 12) & 0x3),
    };
}

[[nodiscard]] constexpr std::uint32_t encodePacketHeader(PacketHeader header) noexcept {
    return static_cast<std::uint32_t>(header.id)
        | (static_cast<std::uint32_t>(header.senderSubClient & 0x3) << 10)
        | (static_cast<std::uint32_t>(header.targetSubClient & 0x3) << 12);
}

}
