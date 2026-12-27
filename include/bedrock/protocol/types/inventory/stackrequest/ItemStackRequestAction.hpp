#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>
#include <stdexcept>

namespace bedrock::protocol {


class ItemStackRequestAction {
public:

    ItemStackRequestAction() = default;
    virtual ~ItemStackRequestAction() = default;

    virtual int32_t getTypeId() const = 0;
    virtual void write(BinaryStream& stream) const = 0;
    virtual void read(ReadOnlyBinaryStream& stream) = 0;

    static std::shared_ptr<ItemStackRequestAction> create(ReadOnlyBinaryStream& stream);
    static std::shared_ptr<ItemStackRequestAction> create(ReadOnlyBinaryStream& stream, uint32_t type);

    [[nodiscard]] static bool isValidItemCount(uint32_t value) noexcept {
        return value >= 1 && value <= 64;
    }

protected:
    enum class Count {
        Items,
        Crafts,
    };

    [[nodiscard]] static bool validCount(uint8_t value, Count kind) noexcept {
        if (kind == Count::Items)
            return isValidItemCount(value);

        return value != 0;
    }

    static uint8_t readCount(ReadOnlyBinaryStream& stream, Count kind) {
        const auto count = stream.readUnsignedByte().value_or(0);
        if (!validCount(count, kind))
            stream.markOverflowed();

        return count;
    }

    static void writeCount(BinaryStream& stream, uint8_t count, Count kind) {
        if (!validCount(count, kind))
            throw std::invalid_argument("Invalid item stack action count");

        stream.writeUnsignedByte(count);
    }

    static uint32_t readCraftId(ReadOnlyBinaryStream& stream) {
        const auto id = stream.readUnsignedVarInt().value_or(0);
        if (id == 0)
            stream.markOverflowed();

        return id;
    }

    static void writeCraftId(BinaryStream& stream, uint32_t id) {
        if (id == 0)
            throw std::invalid_argument("Crafting network ID cannot be zero");

        stream.writeUnsignedVarInt(id);
    }
};

} // namespace bedrock::protocol
