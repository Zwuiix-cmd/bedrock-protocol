#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>

namespace bedrock::protocol {


class ItemStackResponseSlotInfo {
public:
    uint8_t requestedSlot;
    uint8_t slot;
    uint8_t count;
    std::optional<int32_t> itemStackId;
    std::string customName;
    std::optional<std::string> filteredCustomName;
    int32_t durabilityCorrection;

    ItemStackResponseSlotInfo() = default;
    explicit ItemStackResponseSlotInfo(
        const uint8_t& requestedSlotValue,
        const uint8_t& slotValue,
        const uint8_t& countValue,
        const std::optional<int32_t>& itemStackIdValue,
        const std::string& customNameValue,
        const std::optional<std::string>& filteredCustomNameValue,
        const int32_t& durabilityCorrectionValue
    ) :
        requestedSlot(requestedSlotValue),
        slot(slotValue),
        count(countValue),
        itemStackId(itemStackIdValue),
        customName(customNameValue),
        filteredCustomName(filteredCustomNameValue),
        durabilityCorrection(durabilityCorrectionValue) {}

    virtual void read(ReadOnlyBinaryStream& stream) {
        this->requestedSlot = stream.readUnsignedByte().value_or(0);
        this->slot = stream.readUnsignedByte().value_or(0);
        this->count = stream.readUnsignedByte().value_or(0);
        this->itemStackId = stream.readOptional([&]() {
            return stream.readVarInt().value_or(0);
        });
        if (!this->hasConsistentStackId()) {
            stream.markOverflowed();
            return;
        }

        this->customName = stream.readString().value_or("");
        this->filteredCustomName = stream.readOptional([&]() {
            return stream.readString().value_or("");
        });
        this->durabilityCorrection = stream.readVarInt().value_or(0);
        if (!this->hasValidDurabilityCorrection())
            stream.markOverflowed();
    }

    virtual void write(BinaryStream& stream) const {
        if (!this->hasConsistentStackId())
            throw std::invalid_argument("Stack ID presence disagrees with the item count");

        if (!this->hasValidDurabilityCorrection())
            throw std::invalid_argument("Durability correction must fit in an int16");

        stream.writeUnsignedByte(this->requestedSlot);
        stream.writeUnsignedByte(this->slot);
        stream.writeUnsignedByte(this->count);
        stream.writeOptional(this->itemStackId, [&](const auto& value) {
            stream.writeVarInt(value);
        });
        stream.writeString(this->customName);
        stream.writeOptional(this->filteredCustomName, [&](const auto& value) {
            stream.writeString(value);
        });
        stream.writeVarInt(this->durabilityCorrection);
    }

private:
    [[nodiscard]] bool hasConsistentStackId() const noexcept {
        return (this->count != 0) == this->itemStackId.has_value();
    }

    [[nodiscard]] bool hasValidDurabilityCorrection() const noexcept {
        return this->durabilityCorrection >= std::numeric_limits<int16_t>::min() &&
               this->durabilityCorrection <= std::numeric_limits<int16_t>::max();
    }
};

} // namespace bedrock::protocol
