#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/sound/MusicPlaybackFailureEntry.hpp>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace bedrock::protocol {

class ClientboundMusicPlaybackFailurePacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::ClientboundMusicPlaybackFailure;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return "ClientboundMusicPlaybackFailure";
    }

    std::vector<MusicPlaybackFailureEntry> failures;

    void read(ReadOnlyBinaryStream& stream) override {
        failures.clear();
        const auto count = stream.readUnsignedVarInt().value_or(0);
        if (count > MaxFailures || !stream.canReadCollection(count)) {
            stream.markOverflowed();
            return;
        }
        failures.reserve(count);
        for (std::uint32_t i = 0; i < count && !stream.hasOverflowed(); ++i) {
            failures.push_back(stream.readValue<MusicPlaybackFailureEntry>());
        }
    }

    void write(BinaryStream& stream) override {
        if (failures.size() > MaxFailures) {
            throw std::invalid_argument("Too many music playback failures");
        }
        stream.writeList(failures, [&](const MusicPlaybackFailureEntry& failure) {
            failure.write(stream);
        });
    }

private:
    static constexpr std::uint32_t MaxFailures = 28;
};

} // namespace bedrock::protocol
