#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

#include <bedrock/protocol/types/inventory/stackrequest/DeprecatedCraftingResultsEntry.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class DeprecatedCraftingResultsStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 18;

    std::vector<std::shared_ptr<DeprecatedCraftingResultsEntry>> results;
    uint8_t iterations;

    DeprecatedCraftingResultsStackRequestAction() = default;
    virtual ~DeprecatedCraftingResultsStackRequestAction() = default;
    explicit DeprecatedCraftingResultsStackRequestAction(
        const std::vector<std::shared_ptr<DeprecatedCraftingResultsEntry>>& resultsValue,
        const uint8_t& iterationsValue
    ) :
        results(resultsValue),
        iterations(iterationsValue) {}

    static std::shared_ptr<DeprecatedCraftingResultsStackRequestAction> create(ReadOnlyBinaryStream& stream) {
        auto action = std::make_shared<DeprecatedCraftingResultsStackRequestAction>();
        action->read(stream);
        return action;
    }

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->results = stream.readList([&]() {
            auto result = stream.readObject<DeprecatedCraftingResultsEntry>();
            if (!result || !isValidItemCount(result->count))
                stream.markOverflowed();

            return result;
        }, UINT32_MAX, 1);
        if (stream.hasOverflowed())
            return;

        this->iterations = readCount(stream, Count::Crafts);
    }

    void write(BinaryStream& stream) const override {
        stream.writeList(this->results, [&](const auto& result) {
            if (!result || !isValidItemCount(result->count))
                throw std::invalid_argument("Invalid crafting result stack");

            result->write(stream);
        }, UINT32_MAX, 1);
        writeCount(stream, this->iterations, Count::Crafts);
    }
};

} // namespace bedrock::protocol
