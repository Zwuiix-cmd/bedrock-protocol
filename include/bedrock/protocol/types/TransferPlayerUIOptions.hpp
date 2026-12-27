#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

#include <string>

namespace bedrock::protocol {

class TransferPlayerUIOptions {
public:
    std::string titleText;
    std::string bodyText;
    bool titleVisible = false;
    bool bodyVisible = false;
    std::string cancelButtonText;
    bool cancelButtonVisible = false;
    float cancelButtonDelaySeconds = 0.0F;

    void read(ReadOnlyBinaryStream& stream) {
        this->titleText = stream.readString().value_or("");
        this->bodyText = stream.readString().value_or("");
        this->titleVisible = stream.readBool().value_or(false);
        this->bodyVisible = stream.readBool().value_or(false);
        this->cancelButtonText = stream.readString().value_or("");
        this->cancelButtonVisible = stream.readBool().value_or(false);
        this->cancelButtonDelaySeconds = stream.readFloat().value_or(0.0F);
    }

    void write(BinaryStream& stream) const {
        stream.writeString(this->titleText);
        stream.writeString(this->bodyText);
        stream.writeBool(this->titleVisible);
        stream.writeBool(this->bodyVisible);
        stream.writeString(this->cancelButtonText);
        stream.writeBool(this->cancelButtonVisible);
        stream.writeFloat(this->cancelButtonDelaySeconds);
    }
};

} // namespace bedrock::protocol
