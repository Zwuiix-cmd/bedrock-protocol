#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace bedrock::protocol {


class SkinImage {
public:
    uint32_t height = 0;
    uint32_t width = 0;
    std::string data;

    SkinImage() = default;
    explicit SkinImage(const uint32_t& heightValue, const uint32_t& widthValue, const std::string& dataValue)
        : height(heightValue), width(widthValue) {
        if (!this->hasValidSize(dataValue.size()))
            throw std::invalid_argument("Invalid skin image dimensions or RGBA length");

        this->data = dataValue;
    }

    virtual void read(ReadOnlyBinaryStream& stream) {
        this->width = stream.readUnsignedInt().value_or(0);
        this->height = stream.readUnsignedInt().value_or(0);
        const auto pixels = stream.readStringView();
        if (!pixels || !this->hasValidSize(pixels->size())) {
            stream.markOverflowed();
            return;
        }

        this->data.assign(*pixels);
    }

    virtual void write(BinaryStream& stream) const {
        if (!this->hasValidSize(this->data.size()))
            throw std::invalid_argument("Invalid skin image dimensions or RGBA length");

        stream.writeUnsignedInt(this->width);
        stream.writeUnsignedInt(this->height);
        stream.writeString(this->data);
    }

private:
    [[nodiscard]] bool hasValidSize(std::size_t size) const noexcept {
        if (this->width > 4096 || this->height > 4096)
            return false;

        const auto rgbaSize = static_cast<std::size_t>(this->width) * this->height * 4;
        return size == rgbaSize;
    }
};

} // namespace bedrock::protocol
