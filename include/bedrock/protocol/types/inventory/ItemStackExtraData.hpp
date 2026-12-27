#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <bedrock/protocol/types/NetworkNbt.hpp>

#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace bedrock::protocol {


class ItemStackExtraData {
public:
    std::optional<std::shared_ptr<CompoundTag>> nbt;
    std::vector<std::string> canPlaceOn;
    std::vector<std::string> canDestroy;

    ItemStackExtraData() = default;
    explicit ItemStackExtraData(
        const std::optional<std::shared_ptr<CompoundTag>>& nbtValue,
        const std::vector<std::string>& canPlaceOnValue,
        const std::vector<std::string>& canDestroyValue
    ) :
        nbt(nbtValue),
        canPlaceOn(canPlaceOnValue),
        canDestroy(canDestroyValue) {}

    virtual void read(ReadOnlyBinaryStream& stream) {
        this->nbt.reset();
        this->canPlaceOn.clear();
        this->canDestroy.clear();

        const auto marker = stream.readShort();
        if (marker == -1) {
            if (stream.readUnsignedByte() != 1) {
                stream.markOverflowed();
                return;
            }
            auto tag = NetworkNbtSerializer::read(stream, NbtFormat::LittleEndian);
            if (!tag)
                return;

            this->nbt = std::move(tag);
        } else if (marker != 0) {
            stream.markOverflowed();
            return;
        }
        this->canPlaceOn = readBlockNames(stream);
        if (!stream.hasOverflowed())
            this->canDestroy = readBlockNames(stream);
    }

    virtual void write(BinaryStream& stream) const {
        if (this->nbt) {
            if (!*this->nbt)
                throw std::invalid_argument("Missing item NBT compound");

            stream.writeShort(int16_t{-1});
            stream.writeUnsignedByte(uint8_t{1});
            NetworkNbtSerializer::write(stream, *this->nbt, NbtFormat::LittleEndian);
        } else {
            stream.writeShort(int16_t{0});
        }
        writeBlockNames(stream, this->canPlaceOn);
        writeBlockNames(stream, this->canDestroy);
    }

private:
    static std::vector<std::string> readBlockNames(ReadOnlyBinaryStream& stream) {
        std::vector<std::string> names;
        const auto count = stream.readUnsignedInt().value_or(0);
        if (stream.hasOverflowed())
            return names;

        if (count > (stream.size() - stream.position()) / sizeof(uint16_t)) {
            stream.markOverflowed();
            return names;
        }

        for (uint32_t index = 0; index < count && !stream.hasOverflowed(); ++index)
            names.push_back(stream.readStringNBT().value_or(""));

        return names;
    }

    static void writeBlockNames(BinaryStream& stream, const std::vector<std::string>& names) {
        if (names.size() > (std::numeric_limits<uint32_t>::max)())
            throw std::length_error("Too many block names");

        stream.writeUnsignedInt(static_cast<uint32_t>(names.size()));
        for (const auto& name : names)
            stream.writeStringNBT(name);
    }
};

} // namespace bedrock::protocol
