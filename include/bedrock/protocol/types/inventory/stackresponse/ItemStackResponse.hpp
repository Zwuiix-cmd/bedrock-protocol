#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <magic_enum/magic_enum.hpp>
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <vector>

#include <bedrock/protocol/types/inventory/stackresponse/ItemStackResponseContainerInfo.hpp>
namespace bedrock::protocol {


class ItemStackResponse {
public:
    enum class Result : uint8_t {
        Ok = 0,
        Error = 1,
        InvalidRequestActionType = 2,
        ActionRequestNotAllowed = 3,
        ScreenHandlerEndRequestFailed = 4,
        ItemRequestActionHandlerCommitFailed = 5,
        InvalidRequestCraftActionType = 6,
        InvalidCraftRequest = 7,
        InvalidCraftRequestScreen = 8,
        InvalidCraftResult = 9,
        InvalidCraftResultIndex = 10,
        InvalidCraftResultItem = 11,
        InvalidItemNetId = 12,
        MissingCreatedOutputContainer = 13,
        FailedToSetCreatedItemOutputSlot = 14,
        RequestAlreadyInProgress = 15,
        FailedToInitSparseContainer = 16,
        ResultTransferFailed = 17,
        ExpectedItemSlotNotFullyConsumed = 18,
        ExpectedAnywhereItemNotFullyConsumed = 19,
        ItemAlreadyConsumedFromSlot = 20,
        ConsumedTooMuchFromSlot = 21,
        MismatchSlotExpectedConsumedItem = 22,
        MismatchSlotExpectedConsumedItemNetIdVariant = 23,
        FailedToMatchExpectedSlotConsumedItem = 24,
        FailedToMatchExpectedAllowedAnywhereConsumedItem = 25,
        ConsumedItemOutOfAllowedSlotRange = 26,
        ConsumedItemNotAllowed = 27,
        PlayerNotInCreativeMode = 28,
        InvalidExperimentalRecipeRequest = 29,
        FailedToCraftCreative = 30,
        FailedToGetLevelRecipe = 31,
        FailedToFindRecipeByNetId = 32,
        MismatchedCraftingSize = 33,
        MissingInputSparseContainer = 34,
        MismatchedRecipeForInputGridItems = 35,
        EmptyCraftResults = 36,
        FailedToEnchant = 37,
        MissingInputItem = 38,
        InsufficientPlayerLevelToEnchant = 39,
        MissingMaterialItem = 40,
        MissingActor = 41,
        UnknownPrimaryEffect = 42,
        PrimaryEffectOutOfRange = 43,
        PrimaryEffectUnavailable = 44,
        SecondaryEffectOutOfRange = 45,
        SecondaryEffectUnavailable = 46,
        DstContainerEqualToCreatedOutputContainer = 47,
        DstContainerAndSlotEqualToSrcContainerAndSlot = 48,
        FailedToValidateSrcSlot = 49,
        FailedToValidateDstSlot = 50,
        InvalidAdjustedAmount = 51,
        InvalidItemSetType = 52,
        InvalidTransferAmount = 53,
        CannotSwapItem = 54,
        CannotPlaceItem = 55,
        UnhandledItemSetType = 56,
        InvalidRemovedAmount = 57,
        InvalidRegion = 58,
        CannotDropItem = 59,
        CannotDestroyItem = 60,
        InvalidSourceContainer = 61,
        ItemNotConsumed = 62,
        InvalidNumCrafts = 63,
        InvalidCraftResultStackSize = 64,
        CannotRemoveItem = 65,
        CannotConsumeItem = 66,
        ScreenStackError = 67,
    };

    Result result;
    int32_t requestId;
    std::optional<std::vector<std::shared_ptr<ItemStackResponseContainerInfo>>> containerInfos;

    ItemStackResponse() = default;
    explicit ItemStackResponse(
        const Result& resultValue,
        const int32_t& requestIdValue,
        const std::optional<std::vector<std::shared_ptr<ItemStackResponseContainerInfo>>>& containerInfosValue
    ) :
        result(resultValue),
        requestId(requestIdValue),
        containerInfos(containerInfosValue) {
        this->validateContainers();
    }

    virtual void read(ReadOnlyBinaryStream& stream) {
        this->result = static_cast<Result>(stream.readUnsignedByte().value_or(static_cast<uint8_t>(Result::Error)));
        this->requestId = stream.readVarInt().value_or(0);
        this->containerInfos = stream.readOptional([&]() {
            if (this->result != Result::Ok) {
                stream.markOverflowed();
                return std::vector<std::shared_ptr<ItemStackResponseContainerInfo>>{};
            }

            return stream.readObjectList<ItemStackResponseContainerInfo>();
        });
    }

    virtual void write(BinaryStream& stream) const {
        this->validateContainers();
        stream.writeUnsignedByte(magic_enum::enum_integer(this->result));
        stream.writeVarInt(this->requestId);
        stream.writeOptional(this->containerInfos, [&](const auto& list) {
            stream.writeList(list, [&](const auto& container) {
                container->write(stream);
            });
        });
    }

private:
    void validateContainers() const {
        if (this->result != Result::Ok && this->containerInfos.has_value())
            throw std::invalid_argument("A failed item stack response cannot contain container data");
    }
};

} // namespace bedrock::protocol
