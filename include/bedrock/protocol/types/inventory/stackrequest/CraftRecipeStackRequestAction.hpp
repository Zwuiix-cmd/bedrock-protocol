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
        this->recipeId = stream.readUnsignedVarInt().value_or(0);
        if (this->recipeId == 0) {
            stream.markOverflowed();
            return;
        }

        this->repetitions = stream.readUnsignedByte().value_or(0);
    }

    void write(BinaryStream& stream) const override {
        if (this->recipeId == 0)
            throw std::invalid_argument("Craft recipe network ID cannot be zero");

        stream.writeUnsignedVarInt(this->recipeId);
        stream.writeUnsignedByte(this->repetitions);
    }
};

} // namespace bedrock::protocol
