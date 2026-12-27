#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>

#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestSlotInfo.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class DropStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 3;

    uint8_t count;
    std::shared_ptr<ItemStackRequestSlotInfo> source;
    bool randomly;

    DropStackRequestAction() = default;
    virtual ~DropStackRequestAction() = default;
    explicit DropStackRequestAction(
        const uint8_t& countValue,
        const std::shared_ptr<ItemStackRequestSlotInfo>& sourceValue,
        const bool& randomlyValue
    ) :
        count(countValue),
        source(sourceValue),
        randomly(randomlyValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->count = readCount(stream, Count::Items);
        if (stream.hasOverflowed())
            return;

        source = std::make_shared<ItemStackRequestSlotInfo>();
        source->read(stream);
        randomly = stream.readBool().value_or(false);
    }

    void write(BinaryStream& stream) const override {
        writeCount(stream, this->count, Count::Items);
		source->write(stream);
		stream.writeBool(randomly);
    }
};

} // namespace bedrock::protocol
