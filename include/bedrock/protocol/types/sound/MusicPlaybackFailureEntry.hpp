#pragma once

#include <string>

#include <bedrock/protocol/types/sound/MusicPlaybackState.hpp>

namespace bedrock::protocol {

struct MusicPlaybackFailureEntry {
    MusicPlaybackState state = MusicPlaybackState::NotFound;
    std::string description;

    void read(ReadOnlyBinaryStream& stream) {
        state = readMusicPlaybackState(stream);
        description = stream.readString().value_or("");
    }

    void write(BinaryStream& stream) const {
        writeMusicPlaybackState(stream, state);
        stream.writeString(description);
    }
};

} // namespace bedrock::protocol
