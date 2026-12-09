#pragma once

#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/chat/ChatFormatting.hpp>
#include <bedrock/protocol/types/chat/SignedChat.hpp>
#include <bedrock/protocol/util/ProtocolString.hpp>
#include <optional>
#include <string>

namespace bedrock::protocol {

class ChatPacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::Chat;

    PacketIds getId() override {
        return ID;
    }

    std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    SignedChat signedChat;
    std::optional<std::string> roomId;
    std::optional<ChatFormatting> formatting;

    void read(ReadOnlyBinaryStream& stream) override {
        signedChat.read(stream);
        roomId = stream.readOptional([&]() {
            return util::readBoundedString(stream, MaxRoomIdLength);
        });
        formatting = stream.readOptional([&]() {
            return stream.readValue<ChatFormatting>();
        });
    }

    void write(BinaryStream& stream) override {
        signedChat.write(stream);
        stream.writeOptional(roomId, [&](const std::string& value) {
            util::writeBoundedString(stream, value, MaxRoomIdLength);
        });
        stream.writeOptional(formatting, [&](const ChatFormatting& value) {
            value.write(stream);
        });
    }

private:
    static constexpr int MaxRoomIdLength = 128;
};

} // namespace bedrock::protocol
