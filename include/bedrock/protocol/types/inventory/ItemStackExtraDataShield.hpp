#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <bedrock/protocol/types/inventory/ItemStackExtraData.hpp>
namespace bedrock::protocol {


class ItemStackExtraDataShield : public ItemStackExtraData {
public:
    int64_t blockingTick = 0;

    ItemStackExtraDataShield() = default;
    virtual ~ItemStackExtraDataShield() = default;
    explicit ItemStackExtraDataShield(
        const std::optional<std::shared_ptr<CompoundTag>>& nbtValue,
        const std::vector<std::string>& canPlaceOnValue,
        const std::vector<std::string>& canDestroyValue,
        const int64_t& blockingTickValue
    ) :
        ItemStackExtraData(nbtValue, canPlaceOnValue, canDestroyValue),
        blockingTick(blockingTickValue) {}

    void read(ReadOnlyBinaryStream& stream) override {
        ItemStackExtraData::read(stream);
        this->blockingTick = 0;
        if (!stream.hasOverflowed())
            this->blockingTick = stream.readLong().value_or(0);
    }

    void write(BinaryStream& stream) const override {
        ItemStackExtraData::write(stream);
        stream.writeLong(this->blockingTick);
    }
};

} // namespace bedrock::protocol
