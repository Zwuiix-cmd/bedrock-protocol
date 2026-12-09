#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <string_view>

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

namespace bedrock::protocol {

enum class MusicPlaybackState {
    Local,
    Online,
    NotFound,
    Pending,
};

inline constexpr std::array<std::string_view, 4> musicPlaybackStateNames{
    "local",
    "online",
    "notfound",
    "pending",
};

inline MusicPlaybackState readMusicPlaybackState(ReadOnlyBinaryStream& stream) {
    const auto name = stream.readStringView();
    if (name) {
        for (std::size_t i = 0; i < musicPlaybackStateNames.size(); ++i) {
            if (musicPlaybackStateNames[i] == *name) {
                return static_cast<MusicPlaybackState>(i);
            }
        }
        stream.markOverflowed();
    }
    return MusicPlaybackState::NotFound;
}

inline void writeMusicPlaybackState(BinaryStream& stream, MusicPlaybackState state) {
    const auto index = static_cast<std::size_t>(state);
    if (index >= musicPlaybackStateNames.size()) {
        throw std::invalid_argument("Invalid music playback state");
    }
    stream.writeString(musicPlaybackStateNames[index]);
}

} // namespace bedrock::protocol
