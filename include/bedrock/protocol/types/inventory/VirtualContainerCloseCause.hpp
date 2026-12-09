#pragma once

#include <cstdint>

namespace bedrock::protocol {

enum class VirtualContainerCloseCause : std::uint8_t {
    Unknown,
    UserClosed,
    ServerRequested,
    UserBusy,
    ClientNotReady,
    InvalidContents,
    UICreationFailed,
    UICancelled,
};

} // namespace bedrock::protocol
