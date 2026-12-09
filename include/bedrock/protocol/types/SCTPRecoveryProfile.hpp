#pragma once

#include <cstdint>

namespace bedrock::protocol {

enum class SCTPRecoveryProfile : std::uint8_t {
    Conservative = 0,
    Fast = 1,
    Balanced = 2,
};

}
