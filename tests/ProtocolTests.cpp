#include <bedrock/protocol/ActorEventPacket.hpp>
#include <bedrock/protocol/EmotePacket.hpp>
#include <bedrock/protocol/MoveActorAbsolutePacket.hpp>
#include <bedrock/protocol/RequestPermissionsPacket.hpp>
#include <bedrock/protocol/AnimatePacket.hpp>
#include <bedrock/protocol/AvailableActorIdentifiersPacket.hpp>
#include <bedrock/protocol/BlockActorDataPacket.hpp>
#include <bedrock/protocol/BlockEventPacket.hpp>
#include <bedrock/protocol/CameraInstructionPacket.hpp>
#include <bedrock/protocol/ChunkRadiusUpdatedPacket.hpp>
#include <bedrock/protocol/ClientMovementPredictionSyncPacket.hpp>
#include <bedrock/protocol/ClientboundDataStorePacket.hpp>
#include <bedrock/protocol/ClientboundUpdateSoundDataPacket.hpp>
#include <bedrock/protocol/CommandRequestPacket.hpp>
#include <bedrock/protocol/ContainerClosePacket.hpp>
#include <bedrock/protocol/ContainerOpenPacket.hpp>
#include <bedrock/protocol/CraftingDataPacket.hpp>
#include <bedrock/protocol/EditorNetworkPacket.hpp>
#include <bedrock/protocol/GraphicsOverrideParameterPacket.hpp>
#include <bedrock/protocol/InteractPacket.hpp>
#include <bedrock/protocol/InventoryTransactionPacket.hpp>
#include <bedrock/protocol/ItemStackRequestPacket.hpp>
#include <bedrock/protocol/ItemStackResponsePacket.hpp>
#include <bedrock/protocol/LabTablePacket.hpp>
#include <bedrock/protocol/LegacyTelemetryEventPacket.hpp>
#include <bedrock/protocol/LevelEventGenericPacket.hpp>
#include <bedrock/protocol/LevelEventPacket.hpp>
#include <bedrock/protocol/LoginPacket.hpp>
#include <bedrock/protocol/MobEffectPacket.hpp>
#include <bedrock/protocol/ModalFormResponsePacket.hpp>
#include <bedrock/protocol/MovePlayerPacket.hpp>
#include <bedrock/protocol/MovementEffectPacket.hpp>
#include <bedrock/protocol/NetworkSettingsPacket.hpp>
#include <bedrock/protocol/NetworkStackLatencyPacket.hpp>
#include <bedrock/protocol/PacketIds.hpp>
#include <bedrock/protocol/PacketViolationWarningPacket.hpp>
#include <bedrock/protocol/PlayerActionPacket.hpp>
#include <bedrock/protocol/PlayerAuthInputPacket.hpp>
#include <bedrock/protocol/PlayerVideoCapturePacket.hpp>
#include <bedrock/protocol/PlaySoundPacket.hpp>
#include <bedrock/protocol/RequestChunkRadiusPacket.hpp>
#include <bedrock/protocol/ServerboundDataStorePacket.hpp>
#include <bedrock/protocol/SetActorDataPacket.hpp>
#include <bedrock/protocol/SetDifficultyPacket.hpp>
#include <bedrock/protocol/SetHealthPacket.hpp>
#include <bedrock/protocol/SetHudPacket.hpp>
#include <bedrock/protocol/SetPlayerGameTypePacket.hpp>
#include <bedrock/protocol/SetTimePacket.hpp>
#include <bedrock/protocol/StopSoundPacket.hpp>
#include <bedrock/protocol/SubChunkPacket.hpp>
#include <bedrock/protocol/TextPacket.hpp>
#include <bedrock/protocol/TransferPacket.hpp>
#include <bedrock/protocol/UpdateBlockSyncedPacket.hpp>
#include <bedrock/protocol/UpdatePlayerGameTypePacket.hpp>
#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <bedrock/protocol/pool/PacketPool.hpp>
#include <bedrock/protocol/types/ItemInteractionData.hpp>
#include <bedrock/protocol/types/MapInfoRequestPacketClientPixel.hpp>
#include <bedrock/protocol/types/MobEffectIds.hpp>
#include <bedrock/protocol/types/NetworkNbt.hpp>
#include <bedrock/protocol/types/PlayerAuthInputFlags.hpp>
#include <bedrock/protocol/types/command/CommandOriginData.hpp>
#include <bedrock/protocol/types/inventory/InventoryTransactionChangedSlotsHack.hpp>
#include <bedrock/protocol/types/inventory/ItemStackExtraData.hpp>
#include <bedrock/protocol/types/inventory/ItemStackExtraDataShield.hpp>
#include <bedrock/protocol/types/inventory/MismatchTransactionData.hpp>
#include <bedrock/protocol/types/inventory/NetworkInventoryAction.hpp>
#include <bedrock/protocol/types/inventory/NormalTransactionData.hpp>
#include <bedrock/protocol/types/inventory/ReleaseItemTransactionData.hpp>
#include <bedrock/protocol/types/inventory/UseItemOnEntityTransactionData.hpp>
#include <bedrock/protocol/types/inventory/UseItemTransactionData.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/BeaconPaymentStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/CraftReservedStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/CreativeCreateStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/DeprecatedCraftingResultsEntry.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/DeprecatedCraftingResultsStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/GrindstoneStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequest.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/LabTableCombineStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackrequest/TakeStackRequestAction.hpp>
#include <bedrock/protocol/types/inventory/stackresponse/ItemStackResponse.hpp>
#include <bedrock/protocol/types/recipe/MolangItemDescriptor.hpp>
#include <bedrock/protocol/types/recipe/StringIdMetaItemDescriptor.hpp>
#include <bedrock/protocol/types/recipe/TagItemDescriptor.hpp>
#include <bedrock/protocol/types/skin/SkinAnimation.hpp>
#include <bedrock/protocol/types/skin/SkinData.hpp>
#include <bedrock/protocol/types/skin/SkinImage.hpp>

#include "GeneratedPacketCoverage.hpp"

#include <magic_enum/magic_enum.hpp>

#include <cstdint>
#include <exception>
#include <iostream>
#include <initializer_list>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

using namespace bedrock::protocol;

namespace {

void expect(bool condition, std::string_view message) {
    if (!condition) {
        throw std::runtime_error(std::string(message));
    }
}

std::string encodeSignedVarInt(int32_t value) {
    BinaryStream stream;
    stream.writeVarInt(value);
    return stream.getBuffer();
}

std::string binaryString(std::initializer_list<uint8_t> bytes) {
    std::string result;
    result.reserve(bytes.size());
    for (const auto byte : bytes) {
        result.push_back(static_cast<char>(byte));
    }
    return result;
}

void testSignedVarInts() {
    const std::vector<std::pair<int32_t, std::string>> fixtures{
        {0, binaryString({0x00})},
        {1, binaryString({0x02})},
        {-1, binaryString({0x01})},
        {64, binaryString({0x80, 0x01})},
        {std::numeric_limits<int32_t>::max(), binaryString({0xfe, 0xff, 0xff, 0xff, 0x0f})},
        {std::numeric_limits<int32_t>::min(), binaryString({0xff, 0xff, 0xff, 0xff, 0x0f})},
    };

    for (const auto& [value, expectedBytes] : fixtures) {
        const auto encoded = encodeSignedVarInt(value);
        expect(encoded == expectedBytes, "signed VarInt bytes changed");

        ReadOnlyBinaryStream input(encoded);
        const auto decoded = input.readVarInt();
        expect(decoded.has_value() && decoded.value() == value, "signed VarInt roundtrip failed");
        expect(!input.hasOverflowed(), "signed VarInt unexpectedly overflowed");
    }
}

void testStringViewsAndLoginPacket() {
    const std::string stringValue = "connection-request";
    BinaryStream stringOutput;
    stringOutput.writeString(stringValue);

    ReadOnlyBinaryStream stringInput(stringOutput.getBuffer());
    const auto stringView = stringInput.readStringView();
    expect(stringView.has_value() && *stringView == stringValue, "string view did not decode");
    expect(stringInput.position() == stringInput.size(), "string view left unread bytes");

    const std::string byteArrayValue = "jwt-payload";
    ReadOnlyBinaryStream byteArrayInput(byteArrayValue);
    const auto byteArrayView = byteArrayInput.readByteArrayView(byteArrayValue.size());
    expect(byteArrayView.has_value() && *byteArrayView == byteArrayValue, "byte array view did not decode");
    expect(byteArrayInput.position() == byteArrayInput.size(), "byte array view left unread bytes");

    LoginPacket packet;
    packet.protocol = 924;
    packet.authInfoJson = "{\"DisplayName\":\"Kodiak\"}";
    packet.clientDataJwt = "header.payload.signature";

    BinaryStream output;
    packet.write(output);

    LoginPacket decoded;
    ReadOnlyBinaryStream input(output.getBuffer());
    decoded.read(input);
    expect(!input.hasOverflowed(), "valid Login packet overflowed");
    expect(input.position() == input.size(), "valid Login packet left unread bytes");
    expect(decoded.protocol == packet.protocol, "Login protocol changed");
    expect(decoded.authInfoJson == packet.authInfoJson, "Login auth info changed");
    expect(decoded.clientDataJwt == packet.clientDataJwt, "Login client data changed");
}

InventoryTransactionPacket makePacket(InventoryTransactionPacket::Type type) {
    InventoryTransactionPacket packet;
    packet.requestId = 0;

    switch (type) {
        case InventoryTransactionPacket::Type::Normal:
            packet.trData = std::make_shared<NormalTransactionData>();
            break;
        case InventoryTransactionPacket::Type::Mismatch:
            packet.trData = std::make_shared<MismatchTransactionData>();
            break;
        case InventoryTransactionPacket::Type::UseItem: {
            auto data = std::make_shared<UseItemTransactionData>();
            data->actionType = UseItemTransactionData::Action::ClickBlock;
            data->triggerType = TriggerType::PlayerInput;
            data->blockPosition = glm::ivec3(0);
            data->face = 0;
            data->hotbarSlot = 0;
            data->itemInHand = NetworkItemStack{};
            data->playerPosition = glm::vec3(0.0f);
            data->clickPosition = glm::vec3(0.0f);
            data->blockRuntimeId = 0;
            data->clientInteractPrediction = PredictedResult::Failure;
            data->clientCooldownState = 0;
            packet.trData = std::move(data);
            break;
        }
        case InventoryTransactionPacket::Type::UseItemOnEntity: {
            auto data = std::make_shared<UseItemOnEntityTransactionData>();
            data->actorRuntimeId = 0;
            data->actionType = UseItemOnEntityTransactionData::Action::Interact;
            data->hotbarSlot = 0;
            data->itemInHand = NetworkItemStack{};
            data->playerPosition = glm::vec3(0.0f);
            data->clickPosition = glm::vec3(0.0f);
            packet.trData = std::move(data);
            break;
        }
        case InventoryTransactionPacket::Type::ReleaseItem: {
            auto data = std::make_shared<ReleaseItemTransactionData>();
            data->actionType = ReleaseItemTransactionData::Action::Release;
            data->hotbarSlot = 0;
            data->itemInHand = NetworkItemStack{};
            data->headPosition = glm::vec3(0.0f);
            packet.trData = std::move(data);
            break;
        }
    }

    return packet;
}

void testInventoryTransactionTypes() {
    for (const auto type : magic_enum::enum_values<InventoryTransactionPacket::Type>()) {
        auto packet = makePacket(type);
        BinaryStream output;
        packet.write(output);

        InventoryTransactionPacket decoded;
        ReadOnlyBinaryStream input(output.getBuffer());
        decoded.read(input);

        expect(!input.hasOverflowed(), "valid inventory transaction overflowed");
        expect(input.position() == input.size(), "valid inventory transaction left unread bytes");
        expect(decoded.trData != nullptr, "inventory transaction data was not created");
        expect((decoded.getTransaction<UseItemTransactionData>() != nullptr) ==
                   (type == InventoryTransactionPacket::Type::UseItem),
               "Incorrect transaction view");
        expect(decoded.trData->getTypeId() == magic_enum::enum_integer(type), "wrong transaction data type");
    }

    auto packet = makePacket(InventoryTransactionPacket::Type::Mismatch);
    packet.requestId = -1;
    auto changedSlots = std::make_shared<InventoryTransactionChangedSlotsHack>();
    changedSlots->containerId = 5;
    changedSlots->changedSlotIndexes = {1, 200};
    packet.requestChangedSlots.emplace().push_back(changedSlots);

    BinaryStream output;
    packet.write(output);
    const std::string expected{"\x01\x01\x01\x05\x02\x01\xc8\x01\x00", 9};
    expect(output.getBuffer() == expected, "inventory request ID did not use signed VarInt encoding");

    InventoryTransactionPacket decoded;
    ReadOnlyBinaryStream input(output.getBuffer());
    decoded.read(input);
    expect(decoded.requestId == -1, "signed inventory request ID did not roundtrip");
    expect(decoded.requestChangedSlots && decoded.requestChangedSlots->size() == 1, "changed slot list size changed");
    expect(decoded.requestChangedSlots->front()->changedSlotIndexes == std::vector<uint8_t>({1, 200}), "changed slot values changed");
}

void testStackRequestAndResponseIds() {
    ItemStackRequest request;
    request.requestId = -1;
    request.actions.push_back(std::make_shared<LabTableCombineStackRequestAction>());
    request.filterStringCause = 0;

    BinaryStream requestOutput;
    request.write(requestOutput);
    ReadOnlyBinaryStream requestInput(requestOutput.getBuffer());
    ItemStackRequest decodedRequest;
    decodedRequest.read(requestInput);
    expect(decodedRequest.requestId == -1, "item stack request ID did not roundtrip");
    expect(!requestInput.hasOverflowed(), "item stack request overflowed");

    ItemStackResponse response;
    response.result = ItemStackResponse::Result::Error;
    response.requestId = -1;

    BinaryStream responseOutput;
    response.write(responseOutput);
    ReadOnlyBinaryStream responseInput(responseOutput.getBuffer());
    ItemStackResponse decodedResponse;
    decodedResponse.read(responseInput);
    expect(decodedResponse.result == ItemStackResponse::Result::Error, "item stack response result changed");
    expect(decodedResponse.requestId == -1, "item stack response ID did not roundtrip");
    expect(!decodedResponse.containerInfos.has_value(), "error item stack response read container data");
    expect(!responseInput.hasOverflowed(), "item stack response overflowed");
}

void testPlayerAuthInputBlockActions() {
    PlayerAuthInputPacket packet;
    packet.position = glm::vec3(0.0f);
    packet.pitch = 0.0f;
    packet.yaw = 0.0f;
    packet.headYaw = 0.0f;
    packet.moveVecX = 0.0f;
    packet.moveVecZ = 0.0f;
    packet.inputFlags.addFlag(InputData::PerformBlockActions);
    packet.inputMode = InputMode::MouseKeyboard;
    packet.playMode = PlayMode::Normal;
    packet.interactionMode = InteractionMode::Touch;
    packet.interactRotation = glm::vec2(0.0f);
    packet.tick = 0;
    packet.delta = glm::vec3(0.0f);
    packet.blockActions.emplace();
    packet.blockActions->push_back(PlayerBlockAction{});
    packet.analogMoveVecX = 0.0f;
    packet.analogMoveVecZ = 0.0f;
    packet.cameraOrientation = glm::vec3(0.0f);
    packet.rawMove = glm::vec2(0.0f);

    BinaryStream output;
    packet.write(output);

    PlayerAuthInputPacket decoded;
    ReadOnlyBinaryStream input(output.getBuffer());
    decoded.read(input);
    expect(!input.hasOverflowed(), "PlayerAuthInput with block actions overflowed");
    expect(decoded.blockActions.has_value(), "empty-or-nonempty block action optional was disengaged");
    expect(decoded.blockActions->size() == 1, "block action count changed");
    expect(decoded.blockActions->front().actionType == PlayerAction::StopBreak, "block action type changed");

    // A value outside the byte range must not wrap to StartBreak.
    expect(!PlayerBlockAction::isValidActionType(static_cast<PlayerAction>(256)), "block action was truncated");
    expect(!PlayerBlockAction::isValidActionType(PlayerAction::InternalUpdate), "internal action accepted as block action");

    packet.blockActions->clear();
    output.reset();
    packet.write(output);
    PlayerAuthInputPacket emptyDecoded;
    ReadOnlyBinaryStream emptyInput(output.getBuffer());
    emptyDecoded.read(emptyInput);
    expect(!emptyInput.hasOverflowed(), "empty PlayerAuthInput block action list overflowed");
    expect(emptyDecoded.blockActions.has_value() && emptyDecoded.blockActions->empty(), "empty block action list did not engage optional");
}

void testOptionalPacketFields() {
    CameraInstructionPacket packet;
    BinaryStream output;
    packet.write(output);

    CameraInstructionPacket decoded;
    ReadOnlyBinaryStream input(output.getBuffer());
    decoded.read(input);
    expect(!input.hasOverflowed(), "optional camera packet overflowed");
    expect(!decoded.set.has_value(), "absent optional camera field became engaged");
    expect(!decoded.fade.has_value(), "absent optional camera field became engaged");
    expect(!decoded.target.has_value(), "absent optional camera field became engaged");
}

void testMobEffectIdType() {
    static_assert(std::is_same_v<decltype(MobEffectPacket{}.effectId), MobEffectIds>);

    MobEffectPacket packet;
    packet.actorRuntimeId = 42;
    packet.eventId = MobEffectPacket::Event::Add;
    packet.effectId = MobEffectIds::Nausea;
    packet.amplifier = 1;
    packet.particles = true;
    packet.duration = 200;
    packet.tick = 10;
    packet.ambient = false;

    BinaryStream output;
    packet.write(output);

    MobEffectPacket decoded;
    ReadOnlyBinaryStream input(output.getBuffer());
    decoded.read(input);
    expect(decoded.effectId == MobEffectIds::Nausea, "MobEffect effect ID enum changed");
    expect(!input.hasOverflowed(), "MobEffect packet overflowed");
    expect(input.position() == input.size(), "MobEffect packet left unread bytes");
}

void testGeneratedCodecFixes() {
    UpdateBlockSyncedPacket synced;
    synced.blockPosition = {1, -2, 3};
    synced.blockRuntimeId = 7;
    synced.setFlag(UpdateBlockPacket::Flag::Neighbors);
    synced.actorUniqueId = 300;
    synced.updateType = UpdateBlockSyncedPacket::Type::Create;

    BinaryStream syncedOutput;
    synced.write(syncedOutput);
    const std::string expectedSynced{"\x02\x03\x06\x07\x03\x00\xac\x02\x01", 9};
    expect(syncedOutput.getBuffer() == expectedSynced, "UpdateBlockSynced used the wrong VarLong codec");

    UpdateBlockSyncedPacket decodedSynced;
    ReadOnlyBinaryStream syncedInput(syncedOutput.getBuffer());
    decodedSynced.read(syncedInput);
    expect(decodedSynced.blockPosition == synced.blockPosition, "UpdateBlockSynced lost its block position");
    expect(decodedSynced.flags == synced.flags, "UpdateBlockSynced changed combined block flags");
    expect(decodedSynced.actorUniqueId == synced.actorUniqueId, "UpdateBlockSynced actor ID changed");
    expect(decodedSynced.updateType == synced.updateType, "UpdateBlockSynced update type changed");

    SetHudPacket hud;
    hud.hudElements = {HudElement::PaperDoll, HudElement::Armor};
    hud.visibility = HudVisibility::Hide;

    BinaryStream hudOutput;
    hud.write(hudOutput);
    SetHudPacket decodedHud;
    ReadOnlyBinaryStream hudInput(hudOutput.getBuffer());
    decodedHud.read(hudInput);
    expect(decodedHud.hudElements == hud.hudElements, "SetHud enum list changed");
    expect(decodedHud.visibility == hud.visibility, "SetHud visibility changed");

    BinaryStream pixelOutput;
    pixelOutput.writeUnsignedInt(0x44332211);
    pixelOutput.writeUnsignedShort(5 + (2 * MapInfoRequestPacketClientPixel::Y_INDEX_MULTIPLIER));
    MapInfoRequestPacketClientPixel pixel;
    ReadOnlyBinaryStream pixelInput(pixelOutput.getBuffer());
    pixel.read(pixelInput);
    expect(pixel.color == 0x44332211, "map pixel color changed");
    expect(pixel.x == 5 && pixel.y == 2, "map pixel coordinates changed");

    BinaryStream pixelRoundtrip;
    pixel.write(pixelRoundtrip);
    expect(pixelRoundtrip.getBuffer() == pixelOutput.getBuffer(), "map pixel codec did not roundtrip");
}

void testMalformedBuffers() {
    const auto valid = [&]() {
        auto packet = makePacket(InventoryTransactionPacket::Type::UseItem);
        BinaryStream output;
        packet.write(output);
        return output.getBuffer();
    }();

    for (std::size_t length = 0; length < valid.size(); ++length) {
        ReadOnlyBinaryStream input(std::string_view(valid).substr(0, length));
        InventoryTransactionPacket packet;
        try {
            packet.read(input);
        } catch (const std::exception&) {
        } catch (...) {
        }
    }

    const std::string unknownType{"\x00\x00\x63", 3};
    ReadOnlyBinaryStream unknownInput(unknownType);
    InventoryTransactionPacket unknownPacket;
    bool rejected = false;
    try {
        unknownPacket.read(unknownInput);
    } catch (...) {
        rejected = true;
    }
    expect(rejected, "unknown inventory transaction type was accepted");

    auto withTrailingData = valid + std::string{"\x7f", 1};
    ReadOnlyBinaryStream trailingInput(withTrailingData);
    InventoryTransactionPacket trailingPacket;
    trailingPacket.read(trailingInput);
    expect(!trailingInput.hasOverflowed(), "valid packet with trailing data overflowed");
    expect(trailingInput.position() < trailingInput.size(), "trailing data was unexpectedly consumed");
}

void testMalformedCollectionBounds() {
    const std::string oversizedCount{"\xff\xff\xff\x7f", 4};
    ReadOnlyBinaryStream input(oversizedCount);
    const auto values = input.readList([&]() {
        return input.readUnsignedByte().value_or(0);
    });
    expect(values.empty(), "malformed collection unexpectedly decoded entries");
    expect(input.hasOverflowed(), "malformed collection did not stop at the stream boundary");
}

void testTypedPackets() {
    MoveActorAbsolutePacket move{};
    Packet& packet = move;
    expect(packet.tryAs<MoveActorAbsolutePacket>() == &move, "Incorrect packet view");
    expect(!packet.tryAs<EmotePacket>(), "Unrelated packet view accepted");
    move.setFlag(MoveActorAbsolutePacket::Flag::Ground);
    expect(!move.isTeleport(), "Ground is not a teleport");
    move.setFlag(MoveActorAbsolutePacket::Flag::Teleport);
    expect(move.isTeleport(), "Teleport not detected with another flag");
    move.setFlag(MoveActorAbsolutePacket::Flag::Teleport, false);
    expect(!move.isTeleport() && move.hasFlag(MoveActorAbsolutePacket::Flag::Ground), "Incorrect flag removal");

    RequestPermissionsPacket permissions{};
    permissions.customFlags = 0x8000;
    permissions.setFlag(RequestPermissionsPacket::Flag::Mine);
    expect(permissions.customFlags == 0x8002, "Lost unknown permission bits");
    ActorEventPacket actor{};
    actor.eventId = ActorEvent::FishHookHook;
    BinaryStream output;
    actor.write(output);
    ReadOnlyBinaryStream input(output.getBuffer());
    ActorEventPacket decoded{};
    decoded.read(input);
    expect(!input.hasOverflowed() && decoded.eventId == ActorEvent::FishHookHook, "Incorrect actor event");
}

void testPacketPool() {
    generated_packet_tests::run(expect);
    expect(PacketPool::createPacket(PacketIds::Unknown) == nullptr, "PacketPool accepted Unknown packet ID");
    expect(PacketPool::createPacket<InventoryTransactionPacket>() != nullptr, "PacketPool type lookup failed");
    expect(PacketPool::createPacket(PacketIds::CraftingData) != nullptr, "CraftingData was not registered");
    expect(PacketPool::createPacket<CraftingDataPacket>() != nullptr, "CraftingData type was not registered");
    PacketPool::unregisterPacket(PacketIds::CraftingData);
    expect(PacketPool::createPacket(PacketIds::CraftingData) == nullptr, "CraftingData ID remained registered");
    expect(PacketPool::createPacket<CraftingDataPacket>() == nullptr, "CraftingData type remained registered");
    PacketPool::unregisterPacket(PacketIds::CraftingData);
    PacketPool::unregisterPacket(PacketIds::Unknown);
    PacketPool::setup();
    expect(PacketPool::createPacket<CraftingDataPacket>() == nullptr, "setup restored an unregistered packet");
    expect(PacketPool::createPacket<InventoryTransactionPacket>() != nullptr, "unregister removed another packet type");
    expect(PacketPool::createPacket(PacketIds::InventoryTransaction) != nullptr, "unregister removed another packet ID");
}

std::string fromHex(std::string_view hex) {
    auto nibble = [](char c) -> uint8_t {
        if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0');
        if (c >= 'a' && c <= 'f') return static_cast<uint8_t>(c - 'a' + 10);
        if (c >= 'A' && c <= 'F') return static_cast<uint8_t>(c - 'A' + 10);
        throw std::runtime_error("invalid hex char");
    };
    std::string out;
    out.reserve(hex.size() / 2);
    for (std::size_t i = 0; i + 1 < hex.size(); i += 2) {
        out.push_back(static_cast<char>((nibble(hex[i]) << 4) | nibble(hex[i + 1])));
    }
    return out;
}

template <typename TValue>
TValue verifyExactRoundtrip(std::string_view name, const std::string& raw) {
    ReadOnlyBinaryStream input(raw);
    TValue value{};
    value.read(input);
    expect(input.fullyRead(), std::string(name) + ": incomplete decode");

    BinaryStream output;
    value.write(output);
    expect(output.getBuffer() == raw, std::string(name) + ": bytes changed");
    return value;
}

template <typename TPacket>
void verifyGophertunnelRoundtrip(std::string_view name, std::string_view hex) {
    verifyExactRoundtrip<TPacket>(name, fromHex(hex));
}

template <typename TValue>
void verifyReadRejected(std::string_view name, const std::string& raw) {
    ReadOnlyBinaryStream input(raw);
    TValue value{};
    value.read(input);
    expect(input.hasOverflowed(), std::string(name) + ": accepted invalid payload");
}

void testGophertunnelParity() {
    // Bedrock 1.26.70, protocol 2259. Only parameterized text carries Queue.
    verifyGophertunnelRoundtrip<TextPacket>("Raw", "000000026869000000");
    // Reproduce the 46-byte frame including its one-byte packet header.
    verifyGophertunnelRoundtrip<TextPacket>("Translation",
        "01020224" "616161616161616161616161616161616161616161616161616161616161616161616161" "0000000000");
    verifyGophertunnelRoundtrip<TextPacket>("Popup", "00020302686901017800000000");
    verifyGophertunnelRoundtrip<TextPacket>("JukeboxPopup", "00020402686900010234320170010166");
    {
        const auto raw = fromHex("00020402686900010234320170010166");
        ReadOnlyBinaryStream input(raw);
        TextPacket text;
        text.read(input);
        expect(!input.hasOverflowed() && input.position() == input.size(), "incomplete Text decode");
        expect(text.queue && text.xboxUserId == "42" && text.platformChatId == "p" &&
               text.filteredMessage == "f", "Text fields shifted after Queue");
    }
    verifyGophertunnelRoundtrip<NetworkStackLatencyPacket>(
        "NetworkStackLatency",
        "15cd5b070000000001");
    verifyGophertunnelRoundtrip<InteractPacket>(
        "Interact",
        "042a010000c03f00008042000060c0");
    verifyGophertunnelRoundtrip<MovePlayerPacket>(
        "MovePlayer",
        "0a0000204100008c420000a041000070410000b4420000b4420001000064");
    verifyGophertunnelRoundtrip<ItemStackRequestPacket>(
        "ItemStackRequest",
        "0101020a0c37010000040d0032000000001c0000000000000000000000");
    verifyGophertunnelRoundtrip<SubChunkPacket>(
        "SubChunk",
        "00000100000004000000feffffff0100000001010308010201011000000000000000000000000000000000100000000000000000000000000000000010000000000000000000000000000000001000000000000000000000000000000000100000000000000000000000000000000010000000000000000000000000000000001000000000000000000000000000000000100000000000000000000000000000000010000000000000000000000000000000001000000000000000000000000000000000100000000000000000000000000000000010000000000000000000000000000000001000000000000000000000000000000000100000000000000000000000000000000010000000000000000000000000000000001000000000000000000000000000000000000000");
    verifyGophertunnelRoundtrip<SetActorDataPacket>(
        "SetActorData",
        "070200070740040404064b6f6469616b000032");
    verifyGophertunnelRoundtrip<SetTimePacket>("SetTime", "e05d");
    verifyGophertunnelRoundtrip<SetHealthPacket>("SetHealth", "28");
    verifyGophertunnelRoundtrip<SetDifficultyPacket>("SetDifficulty", "02");
    verifyGophertunnelRoundtrip<SetPlayerGameTypePacket>("SetPlayerGameType", "02");
    verifyGophertunnelRoundtrip<RequestChunkRadiusPacket>("RequestChunkRadius", "2020");
    verifyGophertunnelRoundtrip<ChunkRadiusUpdatedPacket>("ChunkRadiusUpdated", "20");
    verifyGophertunnelRoundtrip<ContainerOpenPacket>("ContainerOpen", "01001480010901");
    verifyGophertunnelRoundtrip<ContainerClosePacket>("ContainerClose", "010001");
    verifyGophertunnelRoundtrip<AnimatePacket>("Animate", "01050000000001046e6f6e6500");
    verifyGophertunnelRoundtrip<PlaySoundPacket>("PlaySound", "0a72616e646f6d2e6f72621020300000803f0000803f000000000000");
    verifyGophertunnelRoundtrip<StopSoundPacket>("StopSound", "0a72616e646f6d2e6f72620000");
    verifyGophertunnelRoundtrip<TransferPacket>("Transfer", "10706c61792e6578616d706c652e636f6dbc4a000000");
    verifyGophertunnelRoundtrip<PlayerActionPacket>("PlayerAction", "0100148001141480011402");
    verifyGophertunnelRoundtrip<LevelEventPacket>("LevelEvent", "a21f00002041000080420000204102");
    verifyGophertunnelRoundtrip<BlockEventPacket>("BlockEvent", "148001140204");
    verifyGophertunnelRoundtrip<ActorEventPacket>("ActorEvent", "01020000");

    EntityMetadataCollection meta;
    meta.setFlag(EntityMetadataFlags::Sprinting, true);
    expect(meta.getFlag(EntityMetadataFlags::Sprinting), "EntityMetadataCollection::getFlag(Sprinting) failed");
    meta.set<std::string>(EntityMetadataProperties::Nametag, "Test");
    const auto* name = meta.get<std::string>(EntityMetadataProperties::Nametag);
    expect(name && *name == "Test", "EntityMetadataCollection::get<std::string>(Nametag) failed");
}

void testPlaySoundCoordinates() {
    const auto raw = fromHex("0a72616e646f6d2e6f72621801070000803f0000803f000000000000");
    ReadOnlyBinaryStream input(raw);
    PlaySoundPacket packet{};
    packet.read(input);
    expect(input.fullyRead(), "incomplete PlaySound");
    expect(packet.x == 1.5f && packet.y == -0.125f && packet.z == -0.5f, "lost fractional sound position");
    BinaryStream output;
    packet.write(output);
    expect(output.getBuffer() == raw, "fractional PlaySound changed on write");

    ReadOnlyBinaryStream extended(raw + "X");
    packet.read(extended);
    expect(!extended.hasOverflowed() && !extended.fullyRead(), "unread suffix treated as a complete packet");

    for (std::size_t missing = 1; missing <= 2; ++missing) {
        const auto truncated = raw.substr(0, raw.size() - missing);
        ReadOnlyBinaryStream shortInput(truncated);
        PlaySoundPacket incomplete{};
        incomplete.read(shortInput);
        expect(shortInput.hasOverflowed() && !shortInput.fullyRead(), "PlaySound accepted missing optional markers");
    }
}

void testItemStackResponseResultCodes() {
    for (uint8_t code = 0; code < 68; ++code) {
        const auto response = verifyExactRoundtrip<ItemStackResponse>(
            "ItemStackResponse", binaryString({code, 0x01, 0x00}));
        expect(static_cast<uint8_t>(response.result) == code, "item stack response result code was lost");
        expect(response.requestId == -1, "item stack response request ID changed");
        expect(!response.containerInfos.has_value(), "absent container list became engaged");
    }
}

void testItemInteractionChangedSlots() {
    const auto packet = makePacket(InventoryTransactionPacket::Type::UseItem);
    BinaryStream transaction;
    packet.trData->write(transaction);
    const std::string tail = transaction.getBuffer();

    const auto absent = verifyExactRoundtrip<ItemInteractionData>(
        "ItemInteractionData absent", fromHex("0100") + tail);
    expect(absent.requestId == -1 && !absent.requestChangedSlots, "absent changed slot list became engaged");

    const auto empty = verifyExactRoundtrip<ItemInteractionData>(
        "ItemInteractionData empty", fromHex("010100") + tail);
    expect(empty.requestChangedSlots && empty.requestChangedSlots->empty(), "empty changed slot list was lost");

    const auto single = verifyExactRoundtrip<ItemInteractionData>(
        "ItemInteractionData one slot", fromHex("010101050201c8") + tail);
    expect(single.requestChangedSlots && single.requestChangedSlots->size() == 1, "changed slot count changed");
    const auto& slots = *single.requestChangedSlots->front();
    expect(slots.containerId == 5, "changed slot container changed");
    expect(slots.changedSlotIndexes == std::vector<uint8_t>({1, 200}), "changed slot indexes changed");
}

void testCommandOriginDataOrder() {
    const auto origin = verifyExactRoundtrip<CommandOriginData>(
        "CommandOriginData",
        fromHex("0c636f6d6d616e64626c6f636b"
                "7766554433221100ffeeddccbbaa9988"
                "03726571"
                "0807060504030201"));
    expect(origin.type == CommandOriginData::Type::Block, "command origin type changed");
    expect(origin.uuid == "00112233-4455-6677-8899-aabbccddeeff", "command origin UUID changed");
    expect(origin.requestId == "req", "command origin request ID changed");
    expect(origin.playerActorUniqueId == 0x0102030405060708LL, "command origin actor ID changed");
}

void testGrindstoneActionOrder() {
    const auto action = verifyExactRoundtrip<GrindstoneStackRequestAction>(
        "GrindstoneStackRequestAction", fromHex("040302010705"));
    expect(action.recipeId == 0x01020304U, "grindstone recipe ID changed");
    expect(action.repetitions == 7, "grindstone repetitions changed");
    expect(action.repairCost == -3, "grindstone repair cost changed");
}

void testTodoInventorySource() {
    // Source 99999, no window ID, no flags, slot 5, two empty item stacks.
    const auto action = verifyExactRoundtrip<NetworkInventoryAction>(
        "NetworkInventoryAction", fromHex("9f8d06000005" "0000000000000000" "0000000000000000"));
    expect(action.sourceType == NetworkInventoryAction::Source::Todo, "Todo inventory source was lost");
    expect(!action.windowId && !action.sourceFlags && action.inventorySlot == 5, "inventory action fields changed");
}

void testDeprecatedCraftingResultsDescriptors() {
    // Descriptor, then count 0x0102, runtime ID 300, raw data "xy".
    const std::string tail = fromHex("0201ac02027879");
    auto decode = [&](std::string_view descriptor) {
        const auto entry = verifyExactRoundtrip<DeprecatedCraftingResultsEntry>(
            "DeprecatedCraftingResultsEntry", fromHex(descriptor) + tail);
        expect(entry.count == 0x0102 && entry.blockRuntimeId == 300 && entry.rawExtraData == "xy",
               "crafting result fields changed");
        return entry.descriptor;
    };

    expect(std::holds_alternative<std::monostate>(decode("0000")), "empty descriptor changed");

    const auto named = decode("010101610e");
    const auto* stringId = std::get_if<std::shared_ptr<StringIdMetaItemDescriptor>>(&named);
    expect(stringId && *stringId && (*stringId)->id == "a" && (*stringId)->meta == 7, "name descriptor changed");

    const auto expression = decode("020201710c00");
    const auto* molang = std::get_if<std::shared_ptr<MolangItemDescriptor>>(&expression);
    expect(molang && *molang && (*molang)->molangExpression == "q" && (*molang)->molangVersion == 12,
           "molang descriptor changed");

    const auto tagged = decode("03030174");
    const auto* tag = std::get_if<std::shared_ptr<TagItemDescriptor>>(&tagged);
    expect(tag && *tag && (*tag)->tag == "t", "tag descriptor changed");
}

void testItemExtraData() {
    const auto empty = verifyExactRoundtrip<ItemStackExtraData>("empty item data", std::string(10, '\0'));
    expect(!empty.nbt && empty.canPlaceOn.empty() && empty.canDestroy.empty(), "empty item has extra data");

    const auto raw = fromHex("ffff010a000003010069040302010901006c080100000001007800"
                             "01000000050073746f6e65010000000400646972740807060504030201");
    const auto shield = verifyExactRoundtrip<ItemStackExtraDataShield>("shield data", raw);
    expect(shield.nbt && *shield.nbt, "missing shield compound");
    const auto* number = (*shield.nbt)->get<IntTag>("i");
    expect(number && number->value == 0x01020304, "item NBT did not use little-endian integers");
    expect(shield.canPlaceOn == std::vector<std::string>{"stone"}, "lost placement blocks");
    expect(shield.canDestroy == std::vector<std::string>{"dirt"}, "lost destruction blocks");
    expect(shield.blockingTick == 0x0102030405060708LL, "misplaced shield tick");

    for (const auto& invalid : {fromHex("0100"), fromHex("ffff02"), fromHex("ffff010a0000"),
                                fromHex("000001000000050078"), raw.substr(0, raw.size() - 1)}) {
        ReadOnlyBinaryStream input(invalid);
        ItemStackExtraDataShield incomplete{};
        incomplete.read(input);
        expect(input.hasOverflowed(), "accepted invalid item data");
    }

    const auto network = fromHex("0a000301690600");
    ReadOnlyBinaryStream input(network);
    const auto tag = NetworkNbtSerializer::read(input);
    expect(tag && input.fullyRead(), "network NBT stopped using variable lengths");
    const auto* integer = tag->get<IntTag>("i");
    expect(integer && integer->value == 3, "network NBT stopped using signed varints");
    BinaryStream output;
    NetworkNbtSerializer::write(output, tag);
    expect(output.getBuffer() == network, "network NBT changed on write");

    const auto arrays = fromHex("ffff010a0000070100610200000001ff0b01006201000000feffffff"
                                "0c01006301000000080706050403020104010064080706050403020100"
                                "0000000000000000");
    verifyExactRoundtrip<ItemStackExtraData>("little-endian arrays and long", arrays);
    std::string nested;
    for (int level = 0; level < 514; ++level)
        nested += fromHex("0a0000");

    nested.append(514, '\0');
    ReadOnlyBinaryStream deep(nested);
    expect(!NetworkNbtSerializer::read(deep, NbtFormat::LittleEndian) && deep.hasOverflowed(),
           "accepted item NBT beyond the nesting limit");
}

void testInputFlagOrder() {
    const auto raw = fromHex("022814");
    ReadOnlyBinaryStream input(raw);
    PlayerAuthInputFlags flags;
    flags.readList(input);
    expect(input.fullyRead(), "incomplete input flag list");
    BinaryStream output;
    flags.writeList(output);
    expect(output.getBuffer() == raw, "input flag order changed");

    flags.removeFlag(InputData::Up);
    flags.addFlag(InputData::JumpDown);
    BinaryStream changed;
    flags.writeList(changed);
    expect(changed.getBuffer() == fromHex("022806"), "edited input flags lost their order");

    for (const auto& invalid : {fromHex("022828"), fromHex("018401"), fromHex("0101"), fromHex("01")}) {
        ReadOnlyBinaryStream badInput(invalid);
        flags.readList(badInput);
        expect(badInput.hasOverflowed(), "accepted invalid input flags");
    }
}

void testProtocol2259Payloads() {
    const auto transfer = verifyExactRoundtrip<TransferPacket>(
        "transfer settings", fromHex("0161bc4a0000010154014201000143010000c03f"));
    expect(transfer.uiOptions && transfer.uiOptions->titleText == "T" && transfer.uiOptions->bodyText == "B"
               && transfer.uiOptions->titleVisible && !transfer.uiOptions->bodyVisible
               && transfer.uiOptions->cancelButtonText == "C" && transfer.uiOptions->cancelButtonVisible
               && transfer.uiOptions->cancelButtonDelaySeconds == 1.5F, "incorrect transfer settings");

    const auto effect = verifyExactRoundtrip<MovementEffectPacket>("movement effect", fromHex("01040301"));
    expect(effect.effectType == MovementEffectType::GeyserBoost && effect.duration == -2, "wrong effect encoding");

    const auto warning = verifyExactRoundtrip<PacketViolationWarningPacket>("unknown violation", fromHex("01010000"));
    expect(warning.type == PacketViolationWarningPacket::Type::Unknown
               && warning.severity == PacketViolationWarningPacket::Severity::Unknown, "lost unknown warning fields");

    const auto flags = std::string(18, static_cast<char>(0x80)) + fromHex("40") + std::string(50, '\0');
    const auto sync = verifyExactRoundtrip<ClientMovementPredictionSyncPacket>("actor flags", flags);
    expect(sync.flags.get(132), "lost last actor flag");

    const auto editor = verifyExactRoundtrip<EditorNetworkPacket>("editor data", fromHex("010161020001"));
    expect(editor.rawVariantName == "a" && editor.rawVariantData == fromHex("0001"), "editor payload changed");

    const auto capture = verifyExactRoundtrip<PlayerVideoCapturePacket>(
        "capture start", fromHex("001e0000000178001e0000000178"));
    expect(capture.recording && capture.frameRate == 30 && capture.filePrefix == "x", "capture settings changed");
    const auto stop = verifyExactRoundtrip<PlayerVideoCapturePacket>("capture stop", fromHex("0101"));
    expect(!stop.recording && !stop.filePrefix && !stop.frameRate, "stop retained capture settings");

    const auto sound = verifyExactRoundtrip<ClientboundUpdateSoundDataPacket>(
        "sound fade", fromHex("01000000000000000303000000400000003f"));
    expect(sound.event->duration == 2.0F && sound.event->targetVolume == 0.5F, "incorrect fade settings");
    ReadOnlyBinaryStream mismatch(fromHex("01000000000000000304000000400000003f"));
    ClientboundUpdateSoundDataPacket invalid{};
    invalid.read(mismatch);
    expect(mismatch.hasOverflowed(), "sound variant and event type may not differ");

    const auto event = verifyExactRoundtrip<LegacyTelemetryEventPacket>("achievement", fromHex("0100010009"));
    expect(event.actorUniqueId == -1 && event.usePlayerId && event.rawEventData == fromHex("09"), "wrong event");
    verifyExactRoundtrip<LegacyTelemetryEventPacket>("scoreboard", fromHex("02360013016107"));
    verifyExactRoundtrip<LegacyTelemetryEventPacket>("empty event", fromHex("02380015"));

    const auto change = verifyExactRoundtrip<ClientboundDataStorePacket>(
        "data store operations", fromHex("0300016101010100000001016202000000020178020163"));
    expect(change.values.size() == 3 && change.values[1]->getTypeId() == 1, "incorrect data store operations");
    const auto update = verifyExactRoundtrip<ServerboundDataStorePacket>(
        "data store value", fromHex("016100000000000000f03f02000000"));
    expect(update.update->name == "a" && update.update->updateCount == 2, "data store fields misplaced");
}

void testStackRequestLimits() {
    auto request = std::make_shared<ItemStackRequest>();
    request->requestId = -1;
    request->filterStringCause = 0;
    const auto action = std::make_shared<LabTableCombineStackRequestAction>();
    request->actions.assign(100, action);
    ItemStackRequestPacket packet;
    packet.requests.push_back(request);
    BinaryStream output;
    packet.write(output);
    const auto decoded = verifyExactRoundtrip<ItemStackRequestPacket>("100 actions", output.getBuffer());
    expect(decoded.requests.size() == 1 && decoded.requests[0]->actions.size() == 100, "lost actions at limit");

    const auto reject = [&]() {
        BinaryStream invalid;
        try {
            packet.write(invalid);
        } catch (const std::length_error&) {
            return;
        }
        throw std::runtime_error("wrote an invalid stack request count");
    };
    request->actions.clear();
    reject();
    request->actions.assign(101, action);
    reject();
    request->actions.assign(1, action);
    packet.requests.assign(100, request);
    BinaryStream batch;
    packet.write(batch);
    verifyExactRoundtrip<ItemStackRequestPacket>("100 requests", batch.getBuffer());
    packet.requests.push_back(request);
    reject();
    verifyExactRoundtrip<ItemStackRequestPacket>("empty batch", fromHex("00"));

    const std::string authHeader(57, '\0');
    for (const auto& invalid : {fromHex("000101000100"), fromHex("000001650100")}) {
        ReadOnlyBinaryStream input(authHeader + invalid);
        PlayerAuthInputPacket auth{};
        auth.read(input);
        expect(input.hasOverflowed() && input.position() == authHeader.size() + 4,
               "invalid embedded actions were parsed as vehicle fields");
    }

    for (const auto& invalid : {fromHex("0101000000000000"), fromHex("010165") + std::string(202, '\0'),
                                fromHex("65") + batch.getBuffer().substr(1)}) {
        ReadOnlyBinaryStream input(invalid);
        packet.read(input);
        expect(input.hasOverflowed(), "accepted an invalid stack request count");
    }
}

void testProtocol2259EnumValues() {
    const auto input = verifyExactRoundtrip<PlayerAuthInputPacket>(
        "GamePadAndMouse", std::string(33, '\0') + binaryString({5}) + std::string(56, '\0'));
    expect(input.inputMode == InputMode::GamePadAndMouse, "hybrid input mode changed");

    for (uint8_t profile : {0, 1, 2}) {
        const auto network = verifyExactRoundtrip<NetworkSettingsPacket>(
            "no compression", fromHex("0001ffff000000000000") + binaryString({profile}));
        expect(network.compressionAlgorithm == CompressionAlgorithm::None &&
               static_cast<uint16_t>(network.compressionAlgorithm) == 65535, "incorrect uncompressed mode");
    }

    const auto animate = verifyExactRoundtrip<AnimatePacket>("NoAction", fromHex("00f228000000000000"));
    expect(animate.action == AnimatePacket::Action::NoAction, "no-op animation became a swing");

    const auto game = verifyExactRoundtrip<SetPlayerGameTypePacket>("undefined game mode", fromHex("01"));
    expect(game.gamemode == GameMode::Undefined, "undefined game mode became survival");
    const auto update = verifyExactRoundtrip<UpdatePlayerGameTypePacket>(
        "update undefined game mode", fromHex("01c801808080808001"));
    expect(update.gameMode == GameMode::Undefined, "updated undefined game mode became survival");

    const auto reaction = verifyExactRoundtrip<LabTablePacket>("large smoke reaction", fromHex("01eb06c801b8170c"));
    expect(static_cast<uint8_t>(reaction.reactionType) == 12, "LabTable discarded reaction 12");
    for (uint8_t type : {49, 50, 51}) {
        const auto graphics = verifyExactRoundtrip<GraphicsOverrideParameterPacket>(
            "graphics parameter", fromHex("000000106d696e6563726166743a706c61696e7300") + binaryString({type, 1}));
        expect(static_cast<uint8_t>(graphics.parameterType) == type, "graphics parameter changed");
    }
}

void testSkinImageDimensionsAndPayload() {
    const auto raw = fromHex("0200000001000000080011223344556677");
    auto image = verifyExactRoundtrip<SkinImage>("2x1 skin image", raw);
    expect(image.width == 2 && image.height == 1, "skin dimensions were transposed");
    expect(image.data == fromHex("0011223344556677"), "skin pixels changed");
    verifyExactRoundtrip<SkinImage>("empty image", std::string(9, '\0'));

    const auto animation = verifyExactRoundtrip<SkinAnimation>(
        "skin animation None", raw + fromHex("000000803f00"));
    expect(static_cast<uint8_t>(animation.type) == 0, "missing skin animation became a face animation");
    for (const auto& malformed : {fromHex("02000000010000000700112233445566"),
                                  fromHex("020000000100000009001122334455667788"), raw.substr(0, raw.size() - 1)}) {
        verifyReadRejected<SkinImage>("invalid skin image length", malformed);
    }

    image.data.pop_back();
    BinaryStream output;
    bool rejected = false;
    try {
        image.write(output);
    } catch (const std::exception&) {
        rejected = true;
    }
    expect(rejected, "wrote an invalid RGBA length");
}

void testInventorySlotResponses() {
    const auto raw = fromHex("0100810401010c0001040701010a047465737401047465737400");
    const auto packet = verifyExactRoundtrip<ItemStackResponsePacket>("distinct response slots", raw);
    expect(packet.responses.size() == 1 && packet.responses.front()->containerInfos &&
           packet.responses.front()->containerInfos->size() == 1, "missing container response");
    const auto& slots = packet.responses.front()->containerInfos->front()->slots;
    expect(slots.size() == 1 && slots.front()->requestedSlot == 4 && slots.front()->slot == 7,
           "response confused the requested and actual slots");

    const auto slot = fromHex("0100810401010c0001040401010a0474657374010474657374");
    for (int32_t limit : {-32768, 32767})
        verifyExactRoundtrip<ItemStackResponsePacket>("durability at limit", slot + encodeSignedVarInt(limit));

    for (int32_t invalid : {-32769, 32768})
        verifyReadRejected<ItemStackResponsePacket>("invalid durability", slot + encodeSignedVarInt(invalid));

    verifyExactRoundtrip<ItemStackResponsePacket>("success without containers", fromHex("01000100"));
    verifyReadRejected<ItemStackResponsePacket>("error with containers", fromHex("0101010100"));
    verifyReadRejected<ItemStackResponsePacket>(
        "nonempty slot without a stack ID", fromHex("0100810401010c000104040100047465737401047465737400"));
    verifyReadRejected<ItemStackResponsePacket>(
        "empty slot with a stack ID", fromHex("0100810401010c0001040400010a047465737401047465737400"));
}

void testProtocol2259Validation() {
    const auto swap = fromHex("0102020c000a100000000c00040000000000ffffffff");
    for (int32_t invalid : {0, 1, -2, 2}) {
        verifyReadRejected<ItemStackRequestPacket>(
            "invalid stack request ID", binaryString({1}) + encodeSignedVarInt(invalid) + swap);
    }

    verifyReadRejected<ItemStackRequestPacket>("zero recipe ID", fromHex("0101010a0c000100ffffffff"));
    verifyReadRejected<ItemStackRequestPacket>(
        "zero auto recipe ID", fromHex("0101010b0d00010101010f6d696e6563726166743a73746f6e6500010000ffffffff"));

    const auto action = fromHex("000100000401000100000120020a000000000000000000000000000000000000");
    auto transaction = fromHex("00000064");
    for (int count = 0; count < 100; ++count)
        transaction += action;

    verifyExactRoundtrip<InventoryTransactionPacket>("100 transaction actions", transaction);
    transaction[3] = 101;
    transaction += action;
    verifyReadRejected<InventoryTransactionPacket>("101 transaction actions", transaction);

    const auto origin = fromHex("052f68656c7006706c61796572000102030405060708090a0b0c0d0e0f");
    const auto commandTail = fromHex("070000000000000000066c6174657374");
    verifyExactRoundtrip<CommandRequestPacket>(
        "39-byte command request ID", origin + binaryString({39}) + std::string(39, 'a') + commandTail);
    verifyReadRejected<CommandRequestPacket>(
        "40-byte command request ID", origin + binaryString({40}) + std::string(40, 'a') + commandTail);
    verifyReadRejected<ModalFormResponsePacket>("invalid form JSON", fromHex("05010378797a00"));
    verifyReadRejected<AvailableActorIdentifiersPacket>("missing idlist", fromHex("0a0000"));

    const auto emptySkinFields = std::string(38, '\0') + fromHex("05556e73657400");
    verifyExactRoundtrip<SkinData>("unset appearance JSON", emptySkinFields);
    verifyReadRejected<SkinData>("invalid appearance resource patch",
                                fromHex("00026162") + emptySkinFields.substr(2));
}

void testNetworkNbtKeyOrder() {
    auto block = verifyExactRoundtrip<BlockActorDataPacket>(
        "NBT key order in block actor data", fromHex("0778580a0003017a0e030161b20100"));
    expect(block.nbt && block.nbt->get<IntTag>("z"), "missing NBT key z");
    block.nbt->get<IntTag>("z")->value = 8;
    BinaryStream changed;
    block.write(changed);
    expect(changed.getBuffer() == fromHex("0778580a0003017a10030161b20100"), "NBT edit changed key order");

    CompoundTag copy;
    copy = *block.nbt;
    copy.value.erase("a");
    copy.set("b", std::make_unique<IntTag>(3));
    BinaryStream modified;
    NetworkNbtSerializer::write(modified, copy);
    expect(modified.getBuffer() == fromHex("0a0003017a100301620600"), "NBT copy lost edits or reordered keys");
    expect(block.nbt->get<IntTag>("a") != nullptr, "NBT copy mutated the original");

    verifyExactRoundtrip<AvailableActorIdentifiersPacket>(
        "NBT key order in actor identifiers", fromHex("0a0003017a0e090669646c6973740a0000"));
    for (const auto& hex : {"d41f03017a0e030161b20100", "d41f03017a0e030161b201", "d41f"}) {
        verifyExactRoundtrip<LevelEventGenericPacket>("NBT event termination", fromHex(hex));
    }

    const auto truncated = fromHex("d41f03017a80");
    ReadOnlyBinaryStream input(truncated);
    LevelEventGenericPacket packet{};
    bool rejected = false;
    try {
        packet.read(input);
    } catch (const std::exception&) {
        rejected = true;
    }
    expect(rejected || input.hasOverflowed(), "accepted a truncated event NBT value");
}

void testStackRequestActionLimits() {
    const auto verifyByteLimits = [](std::string_view name, std::string_view hex, std::size_t offset, uint8_t maximum) {
        auto raw = fromHex(hex);
        for (auto quantity : {uint8_t{1}, maximum}) {
            raw.at(offset) = static_cast<char>(quantity);
            verifyExactRoundtrip<ItemStackRequestPacket>(name, raw);
        }

        raw.at(offset) = 0;
        verifyReadRejected<ItemStackRequestPacket>(name, raw);
        if (maximum != std::numeric_limits<uint8_t>::max()) {
            raw.at(offset) = static_cast<char>(maximum + 1);
            verifyReadRejected<ItemStackRequestPacket>(name, raw);
        }
    };
    const auto rejectWrite = [](std::string_view name, auto&& value) {
        BinaryStream output;
        try {
            value.write(output);
        } catch (const std::logic_error&) {
            return;
        }
        expect(false, std::string(name) + ": wrote invalid payload");
    };

    const std::string_view take = "0101010000010c000a100000000c00040000000000ffffffff";
    verifyByteLimits("take quantity", take, 5, 64);
    verifyByteLimits("place quantity", "0101010101010c000a100000000c00040000000000ffffffff", 5, 64);
    verifyByteLimits("drop quantity", "0101010303010c000a100000000000ffffffff", 5, 64);
    verifyByteLimits("destroy quantity", "0101010404010c000a1000000000ffffffff", 5, 64);
    verifyByteLimits("consume quantity", "0101010505010c000a1000000000ffffffff", 5, 64);

    const auto beaconPrefix = fromHex("010101080a");
    const auto requestTail = fromHex("00ffffffff");
    for (int32_t primary : {0, 38}) {
        for (int32_t secondary : {0, 38}) {
            verifyExactRoundtrip<ItemStackRequestPacket>(
                "beacon effects",
                beaconPrefix + encodeSignedVarInt(primary) + encodeSignedVarInt(secondary) + requestTail);
        }
    }

    for (int32_t invalid : {-1, 39}) {
        verifyReadRejected<ItemStackRequestPacket>(
            "beacon primary effect", beaconPrefix + encodeSignedVarInt(invalid) + binaryString({0}) + requestTail);
        verifyReadRejected<ItemStackRequestPacket>(
            "beacon secondary effect", beaconPrefix + binaryString({0}) + encodeSignedVarInt(invalid) + requestTail);
    }

    const std::string_view craftAuto = "0101010b0de601010101010f6d696e6563726166743a73746f6e6500010000ffffffff";
    const std::string_view craftResults =
        "01010112140101010f6d696e6563726166743a73746f6e65000100020a000000000000000000000100ffffffff";
    verifyByteLimits("craft recipe repetitions", "0101010a0ce6010100ffffffff", 7, 255);
    verifyByteLimits("auto craft repetitions", craftAuto, 7, 255);
    verifyByteLimits("creative repetitions", "0101010c0ec8010100ffffffff", 7, 255);
    verifyByteLimits("grindstone repetitions", "0101010e10e6000000010600ffffffff", 9, 255);
    verifyByteLimits("loom repetitions", "0101010f11067374726970650100ffffffff", 12, 255);
    verifyByteLimits("disc press repetitions", "0101011012056d757369630100ffffffff", 11, 255);
    verifyByteLimits("craft results iterations", craftResults, 39, 255);
    verifyByteLimits("craft result quantity low byte", craftResults, 25, 64);

    const auto unknownRecipe = fromHex("0101010d0f000000000000ffffffff");
    verifyExactRoundtrip<ItemStackRequestPacket>("optional zero recipe ID", unknownRecipe);

    verifyExactRoundtrip<ItemStackRequestPacket>("first creative ID", fromHex("0101010c0e010100ffffffff"));
    verifyReadRejected<ItemStackRequestPacket>("zero creative ID", fromHex("0101010c0e000100ffffffff"));

    const auto discPrefix = fromHex("0101011012");
    const auto discTail = binaryString({1}) + requestTail;
    verifyExactRoundtrip<ItemStackRequestPacket>(
        "256-byte disc press name", discPrefix + fromHex("8002") + std::string(256, 'a') + discTail);
    verifyReadRejected<ItemStackRequestPacket>(
        "257-byte disc press name", discPrefix + fromHex("8102") + std::string(257, 'a') + discTail);

    verifyReadRejected<ItemStackRequestPacket>("empty craft results", fromHex("0101011214000100ffffffff"));
    auto oversizedResult = fromHex(craftResults);
    oversizedResult.replace(25, 2, binaryString({0, 1}));
    verifyReadRejected<ItemStackRequestPacket>("craft result quantity 256", oversizedResult);

    auto ingredient = fromHex(craftAuto);
    ingredient.replace(28, 2, binaryString({255, 255}));
    verifyExactRoundtrip<ItemStackRequestPacket>("auto craft ingredient quantity 65535", ingredient);
    ingredient.replace(28, 2, binaryString({0, 0}));
    verifyReadRejected<ItemStackRequestPacket>("zero auto craft ingredient quantity", ingredient);

    auto takePacket = verifyExactRoundtrip<ItemStackRequestPacket>("take action", fromHex(take));
    auto* takeAction = dynamic_cast<TakeStackRequestAction*>(takePacket.requests.front()->actions.front().get());
    expect(takeAction, "unexpected take action type");
    takeAction->count = 64;
    auto maximumTake = fromHex(take);
    maximumTake.at(5) = 64;
    BinaryStream takeOutput;
    takePacket.write(takeOutput);
    expect(takeOutput.getBuffer() == maximumTake, "wrong encoding at maximum take count");
    takeAction->count = 65;
    rejectWrite("take quantity 65", takePacket);

    BeaconPaymentStackRequestAction beacon(0, 38);
    BinaryStream beaconOutput;
    beacon.write(beaconOutput);
    expect(beaconOutput.getBuffer() == fromHex("004c"), "wrong encoding at maximum beacon effect");
    beacon.secondaryEffectId = 39;
    rejectWrite("beacon secondary effect 39", beacon);

    rejectWrite("zero creative ID", CreativeCreateStackRequestAction(0, 1));
    rejectWrite("257-byte disc press name", CraftReservedStackRequestAction(std::string(257, 'a'), 1));
    rejectWrite("empty craft results", DeprecatedCraftingResultsStackRequestAction({}, 1));
}

} // namespace

int main() {
    try {
        testSignedVarInts();
        testStringViewsAndLoginPacket();
        testInventoryTransactionTypes();
        testStackRequestAndResponseIds();
        testPlayerAuthInputBlockActions();
        testOptionalPacketFields();
        testMobEffectIdType();
        testGeneratedCodecFixes();
        testMalformedBuffers();
        testMalformedCollectionBounds();
        testTypedPackets();
        testPacketPool();
        testPlaySoundCoordinates();
        testItemStackResponseResultCodes();
        testItemInteractionChangedSlots();
        testCommandOriginDataOrder();
        testGrindstoneActionOrder();
        testTodoInventorySource();
        testDeprecatedCraftingResultsDescriptors();
        testItemExtraData();
        testInputFlagOrder();
        testProtocol2259Payloads();
        testStackRequestLimits();
        testProtocol2259EnumValues();
        testSkinImageDimensionsAndPayload();
        testInventorySlotResponses();
        testProtocol2259Validation();
        testNetworkNbtKeyOrder();
        testStackRequestActionLimits();
        testGophertunnelParity();
    } catch (const std::exception& exception) {
        std::cerr << "protocol tests failed: " << exception.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "protocol tests failed with an unknown exception\n";
        return 1;
    }

    std::cout << "protocol tests passed\n";
    return 0;
}
