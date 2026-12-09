#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/sound/MusicPlaybackFailureEntry.hpp>
#include <cstdint>
#include <vector>

namespace bedrock::protocol {

class ClientboundMusicPlaybackFailurePacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::ClientboundMusicPlaybackFailure;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    std::vector<MusicPlaybackFailureEntry> failures;

    void read(ReadOnlyBinaryStream& stream) override {
        failures = stream.readList([&]() {
            return stream.readValue<MusicPlaybackFailureEntry>();
        });
    }

    void write(BinaryStream& stream) override {
        stream.writeList(failures, [&](const MusicPlaybackFailureEntry& failure) {
            failure.write(stream);
        });
    }
};

} // namespace bedrock::protocol
