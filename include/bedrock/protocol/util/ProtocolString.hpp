#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

namespace bedrock::protocol::util {

inline bool exceedsUtf8Length(std::string_view value, std::size_t limit) {
    return static_cast<std::size_t>(std::ranges::count_if(value, [](unsigned char byte) {
        return (byte & 0xC0) != 0x80;
    })) > limit;
}

inline std::string readBoundedString(ReadOnlyBinaryStream& stream, std::size_t limit) {
    const auto value = stream.readStringView().value_or("");
    if (exceedsUtf8Length(value, limit)) {
        stream.markOverflowed();
        return {};
    }
    return std::string(value);
}

inline void writeBoundedString(BinaryStream& stream, std::string_view value, std::size_t limit) {
    if (exceedsUtf8Length(value, limit)) {
        throw std::invalid_argument("Protocol string exceeds its character limit");
    }
    stream.writeString(value);
}

} // namespace bedrock::protocol::util
