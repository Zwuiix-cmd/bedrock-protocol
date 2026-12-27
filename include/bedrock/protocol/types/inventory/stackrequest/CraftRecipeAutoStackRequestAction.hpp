#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

#include <bedrock/protocol/types/recipe/RecipeIngredient.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class CraftRecipeAutoStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 11;

    uint32_t recipeId;
    uint8_t repetitions;
    std::vector<std::shared_ptr<RecipeIngredient>> ingredients;

    CraftRecipeAutoStackRequestAction() = default;
    virtual ~CraftRecipeAutoStackRequestAction() = default;
    explicit CraftRecipeAutoStackRequestAction(
        const uint32_t& recipeIdValue,
        const uint8_t& repetitionsValue,
        const std::vector<std::shared_ptr<RecipeIngredient>>& ingredientsValue
    ) :
        recipeId(recipeIdValue),
        repetitions(repetitionsValue),
        ingredients(ingredientsValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->recipeId = readCraftId(stream);
        if (stream.hasOverflowed())
            return;

        this->repetitions = readCount(stream, Count::Crafts);
        if (stream.hasOverflowed())
            return;

        this->ingredients = stream.readList([&]() {
            auto ingredient = std::make_shared<RecipeIngredient>();
            ingredient->readStackRequest(stream);
            return ingredient;
        });
    }

    void write(BinaryStream& stream) const override {
        writeCraftId(stream, this->recipeId);
        writeCount(stream, this->repetitions, Count::Crafts);
        stream.writeList(this->ingredients, [&](const auto& item) {
            if (!item)
                throw std::invalid_argument("Missing auto-craft ingredient");

            item->writeStackRequest(stream);
        });
    }
};

} // namespace bedrock::protocol
