#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>

#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class CreativeCreateStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 12;

    uint32_t creativeItemId;
    uint8_t repetitions;

    CreativeCreateStackRequestAction() = default;
    virtual ~CreativeCreateStackRequestAction() = default;
    explicit CreativeCreateStackRequestAction(const uint32_t& creativeItemIdValue, const uint8_t& repetitionsValue) : creativeItemId(creativeItemIdValue), repetitions(repetitionsValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->creativeItemId = readCraftId(stream);
        if (stream.hasOverflowed())
            return;

        this->repetitions = readCount(stream, Count::Crafts);
    }

    void write(BinaryStream& stream) const override {
        writeCraftId(stream, this->creativeItemId);
        writeCount(stream, this->repetitions, Count::Crafts);
    }
};

} // namespace bedrock::protocol
