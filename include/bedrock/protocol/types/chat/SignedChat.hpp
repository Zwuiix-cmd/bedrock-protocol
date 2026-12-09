#pragma once

#include <string>

#include <bedrock/protocol/util/ProtocolString.hpp>

namespace bedrock::protocol {

struct SignedChat {
    std::string keyId;
    std::string senderId;
    std::string messageId;
    std::string scanText;
    std::string redactedText;
    std::string authorName;
    std::string signature;

    void read(ReadOnlyBinaryStream& stream) {
        keyId = util::readBoundedString(stream, MaxKeyIdLength);
        senderId = util::readBoundedString(stream, MaxSenderIdLength);
        messageId = util::readBoundedString(stream, MaxMessageIdLength);
        scanText = util::readBoundedString(stream, MaxTextLength);
        redactedText = util::readBoundedString(stream, MaxTextLength);
        authorName = util::readBoundedString(stream, MaxAuthorNameLength);
        signature = util::readBoundedString(stream, MaxSignatureLength);
    }

    void write(BinaryStream& stream) const {
        util::writeBoundedString(stream, keyId, MaxKeyIdLength);
        util::writeBoundedString(stream, senderId, MaxSenderIdLength);
        util::writeBoundedString(stream, messageId, MaxMessageIdLength);
        util::writeBoundedString(stream, scanText, MaxTextLength);
        util::writeBoundedString(stream, redactedText, MaxTextLength);
        util::writeBoundedString(stream, authorName, MaxAuthorNameLength);
        util::writeBoundedString(stream, signature, MaxSignatureLength);
    }

private:
    static constexpr int MaxKeyIdLength = 128;
    static constexpr int MaxSenderIdLength = 64;
    static constexpr int MaxMessageIdLength = 64;
    static constexpr int MaxTextLength = 512;
    static constexpr int MaxAuthorNameLength = 192;
    static constexpr int MaxSignatureLength = 256;
};

} // namespace bedrock::protocol
