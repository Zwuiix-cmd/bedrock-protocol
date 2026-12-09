#pragma once

#include <cstdint>
#include <string_view>

namespace bedrock::protocol {

inline constexpr std::uint32_t ProtocolVersion_26_60 = 2225;
inline constexpr std::uint32_t ProtocolVersion_26_70 = 2259;
inline constexpr std::uint32_t CurrentProtocolVersion = ProtocolVersion_26_70;
inline constexpr std::string_view CurrentGameVersion = "1.26.70";

}
