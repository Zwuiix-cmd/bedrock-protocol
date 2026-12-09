#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/sound/MusicPlaybackState.hpp>
#include <cstdint>
#include <string>

namespace bedrock::protocol {

class ClientboundOnlineMusicPlaybackResponsePacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::ClientboundOnlineMusicPlaybackResponse;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return "ClientboundOnlineMusicPlaybackResponse";
    }

    std::uint32_t requestId = 0;
    MusicPlaybackState state = MusicPlaybackState::NotFound;
    std::string sharedMetadata;
    std::string playbackContent;

    void read(ReadOnlyBinaryStream& stream) override {
        requestId = stream.readUnsignedInt().value_or(0);
        state = readMusicPlaybackState(stream);
        sharedMetadata = stream.readString().value_or("");
        playbackContent = stream.readString().value_or("");
    }

    void write(BinaryStream& stream) override {
        stream.writeUnsignedInt(requestId);
        writeMusicPlaybackState(stream, state);
        stream.writeString(sharedMetadata);
        stream.writeString(playbackContent);
    }
};

} // namespace bedrock::protocol
