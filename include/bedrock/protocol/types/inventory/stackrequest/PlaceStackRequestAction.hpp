#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>

#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestSlotInfo.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class PlaceStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 1;

    uint8_t count;
    std::shared_ptr<ItemStackRequestSlotInfo> source;
    std::shared_ptr<ItemStackRequestSlotInfo> destination;

    PlaceStackRequestAction() = default;
    virtual ~PlaceStackRequestAction() = default;
    explicit PlaceStackRequestAction(
        const uint8_t& countValue,
        const std::shared_ptr<ItemStackRequestSlotInfo>& sourceValue,
        const std::shared_ptr<ItemStackRequestSlotInfo>& destinationValue
    ) :
        count(countValue),
        source(sourceValue),
        destination(destinationValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->count = readCount(stream, Count::Items);
        if (stream.hasOverflowed())
            return;

        source = std::make_shared<ItemStackRequestSlotInfo>();
        source->read(stream);
        destination = std::make_shared<ItemStackRequestSlotInfo>();
        destination->read(stream);
    }

    void write(BinaryStream& stream) const override {
        writeCount(stream, this->count, Count::Items);
		source->write(stream);
		destination->write(stream);
    }
};

} // namespace bedrock::protocol
