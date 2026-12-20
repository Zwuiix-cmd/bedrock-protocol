#pragma once

#include <cstdint>

namespace bedrock::protocol::detail {

template <typename Storage, typename Flag>
[[nodiscard]] constexpr bool hasFlag(Storage flags, Flag flag) noexcept {
    return (static_cast<std::uint64_t>(flags) & static_cast<std::uint64_t>(flag)) != 0;
}

template <typename Storage, typename Flag>
constexpr void setFlag(Storage& flags, Flag flag, bool enabled) noexcept {
    const auto mask = static_cast<std::uint64_t>(flag);
    const auto value = static_cast<std::uint64_t>(flags);
    flags = static_cast<Storage>(enabled ? value | mask : value & ~mask);
}

} // namespace bedrock::protocol::detail
