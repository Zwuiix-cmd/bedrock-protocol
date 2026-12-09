#pragma once

#include <cstdint>

namespace bedrock::protocol {

enum class VirtualContainerCloseKind : std::uint8_t {
    Request,
    Closed,
    Confirmed,
};

} // namespace bedrock::protocol
