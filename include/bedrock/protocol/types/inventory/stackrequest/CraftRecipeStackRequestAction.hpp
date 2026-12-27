#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <stdexcept>

#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class CraftRecipeStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 10;

    uint32_t recipeId;
    uint8_t repetitions;

    CraftRecipeStackRequestAction() = default;
    virtual ~CraftRecipeStackRequestAction() = default;
    explicit CraftRecipeStackRequestAction(const uint32_t& recipeIdValue, const uint8_t& repetitionsValue) : recipeId(recipeIdValue), repetitions(repetitionsValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->recipeId = readCraftId(stream);
        if (stream.hasOverflowed())
            return;

        this->repetitions = readCount(stream, Count::Crafts);
    }

    void write(BinaryStream& stream) const override {
        writeCraftId(stream, this->recipeId);
        writeCount(stream, this->repetitions, Count::Crafts);
    }
};

} // namespace bedrock::protocol
