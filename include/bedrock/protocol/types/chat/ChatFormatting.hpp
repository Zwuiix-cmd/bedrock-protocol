#pragma once

#include <optional>
#include <string>

#include <bedrock/protocol/util/ProtocolString.hpp>

namespace bedrock::protocol {

struct ChatFormatting {
    std::optional<std::string> namePrefix;
    std::optional<std::string> namePostfix;
    std::optional<std::string> messagePrefix;
    std::optional<std::string> messagePostfix;

    void read(ReadOnlyBinaryStream& stream) {
        const auto readAffix = [&]() {
            return util::readBoundedString(stream, MaxAffixLength);
        };
        namePrefix = stream.readOptional(readAffix);
        namePostfix = stream.readOptional(readAffix);
        messagePrefix = stream.readOptional(readAffix);
        messagePostfix = stream.readOptional(readAffix);
    }

    void write(BinaryStream& stream) const {
        const auto writeAffix = [&](const std::string& affix) {
            util::writeBoundedString(stream, affix, MaxAffixLength);
        };
        stream.writeOptional(namePrefix, writeAffix);
        stream.writeOptional(namePostfix, writeAffix);
        stream.writeOptional(messagePrefix, writeAffix);
        stream.writeOptional(messagePostfix, writeAffix);
    }

private:
    static constexpr int MaxAffixLength = 64;
};

} // namespace bedrock::protocol
