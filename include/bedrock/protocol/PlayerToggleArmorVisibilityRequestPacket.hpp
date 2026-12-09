#pragma once

#include <bedrock/protocol/Packet.hpp>

namespace bedrock::protocol {

class PlayerToggleArmorVisibilityRequestPacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::PlayerToggleArmorVisibilityRequest;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return "PlayerToggleArmorVisibilityRequest";
    }

    bool hideArmor = false;

    void read(ReadOnlyBinaryStream& stream) override {
        hideArmor = stream.readBool().value_or(false);
    }

    void write(BinaryStream& stream) override {
        stream.writeBool(hideArmor);
    }
};

} // namespace bedrock::protocol
