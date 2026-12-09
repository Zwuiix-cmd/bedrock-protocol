#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

namespace bedrock::protocol {

struct SoundAttachOptions {
    std::uint64_t actorRuntimeId = 0;

    void read(ReadOnlyBinaryStream& stream) {
        actorRuntimeId = stream.readActorRuntimeID().value_or(0);
    }

    void write(BinaryStream& stream) const {
        stream.writeActorRuntimeID(actorRuntimeId);
    }
};

}
