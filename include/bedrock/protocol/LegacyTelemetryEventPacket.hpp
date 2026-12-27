#pragma once

#include <cstdint>
#include <exception>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>
#include <bedrock/protocol/Packet.hpp>
#include <bedrock/protocol/types/ActorEvent.hpp>
#include <bedrock/protocol/types/AttributeEnvironmentPayloadType.hpp>
#include <bedrock/protocol/types/AttributeLayerSettingsWeightType.hpp>
#include <bedrock/protocol/types/AttributeLayerSyncType.hpp>
#include <bedrock/protocol/types/entity/AttributeModifierOperation.hpp>
#include <bedrock/protocol/types/entity/AttributeModifierTargetOperand.hpp>
#include <bedrock/protocol/types/AttributeValueColorType.hpp>
#include <bedrock/protocol/types/AttributeValueType.hpp>
#include <bedrock/protocol/types/camera/CameraAimAssistPresetsPacketOperation.hpp>
#include <bedrock/protocol/types/ChatRestrictionLevel.hpp>
#include <bedrock/protocol/types/command/CommandParameterTypes.hpp>
#include <bedrock/protocol/types/inventory/ContainerIds.hpp>
#include <bedrock/protocol/types/inventory/ContainerUIIds.hpp>
#include <bedrock/protocol/types/recipe/CraftingRecipeBlockName.hpp>
#include <bedrock/protocol/types/ddui/DataStoreOperationType.hpp>
#include <bedrock/protocol/types/ddui/update/DataStoreUpdateValueType.hpp>
#include <bedrock/protocol/types/BuildPlatform.hpp>
#include <bedrock/protocol/types/DimensionIds.hpp>
#include <bedrock/protocol/types/DimensionNameIds.hpp>
#include <bedrock/protocol/types/cereal/DynamicValueType.hpp>
#include <bedrock/protocol/types/EditorLevelMigrationVersion.hpp>
#include <bedrock/protocol/types/EditorWorldType.hpp>
#include <bedrock/protocol/types/EducationEditionOffer.hpp>
#include <bedrock/protocol/types/entity/EntityIds.hpp>
#include <bedrock/protocol/types/entity/EntityMetadataFlags.hpp>
#include <bedrock/protocol/types/entity/EntityMetadataProperties.hpp>
#include <bedrock/protocol/types/recipe/FurnaceRecipeBlockName.hpp>
#include <bedrock/protocol/types/GameRuleType.hpp>
#include <bedrock/protocol/types/GeneratorType.hpp>
#include <bedrock/protocol/types/LevelEvent.hpp>
#include <bedrock/protocol/types/LevelSoundEvent.hpp>
#include <bedrock/protocol/types/MemoryCategory.hpp>
#include <bedrock/protocol/types/MultiplayerGameVisibility.hpp>
#include <bedrock/protocol/types/ParticleIds.hpp>
#include <bedrock/protocol/types/PlayerAction.hpp>
#include <bedrock/protocol/types/entity/PlayerMetadataFlags.hpp>
#include <bedrock/protocol/types/ScreenCloseReason.hpp>
#include <bedrock/protocol/types/SubChunkPacketHeightMapType.hpp>
#include <bedrock/protocol/types/SubChunkRequestResult.hpp>
#include <bedrock/protocol/types/SyncWorldClocksType.hpp>
#include <bedrock/protocol/types/UIProfile.hpp>
#include <bedrock/protocol/types/inventory/WindowTypes.hpp>
#include <bedrock/protocol/types/AgentActionType.hpp>
#include <bedrock/protocol/types/ArmorSlot.hpp>
#include <bedrock/protocol/types/sound/AudioContentPlaybackType.hpp>
#include <bedrock/protocol/types/login/AuthenticationType.hpp>
#include <bedrock/protocol/types/BossBarColor.hpp>
#include <bedrock/protocol/types/BossBarOverlay.hpp>
#include <bedrock/protocol/types/camera/CameraAimAssistActionType.hpp>
#include <bedrock/protocol/types/camera/CameraAimAssistTargetMode.hpp>
#include <bedrock/protocol/types/camera/CameraSetInstructionEaseType.hpp>
#include <bedrock/protocol/types/command/CommandPermissions.hpp>
#include <bedrock/protocol/types/CompressionAlgorithm.hpp>
#include <bedrock/protocol/types/ControlScheme.hpp>
#include <bedrock/protocol/types/inventory/CursorItemDragState.hpp>
#include <bedrock/protocol/types/EmoteType.hpp>
#include <bedrock/protocol/types/furnace/FurnaceLayout.hpp>
#include <bedrock/protocol/types/furnace/FurnaceLeftTab.hpp>
#include <bedrock/protocol/types/furnace/FurnaceType.hpp>
#include <bedrock/protocol/types/GameMode.hpp>
#include <bedrock/protocol/types/GraphicsMode.hpp>
#include <bedrock/protocol/types/GraphicsOverrideParameterType.hpp>
#include <bedrock/protocol/types/inventory/HandSlot.hpp>
#include <bedrock/protocol/types/hud/HudElement.hpp>
#include <bedrock/protocol/types/hud/HudVisibility.hpp>
#include <bedrock/protocol/types/InputMode.hpp>
#include <bedrock/protocol/types/InteractionMode.hpp>
#include <bedrock/protocol/types/inventory/InventoryLayout.hpp>
#include <bedrock/protocol/types/inventory/InventoryLeftTab.hpp>
#include <bedrock/protocol/types/inventory/InventoryRightTab.hpp>
#include <bedrock/protocol/types/recipe/ItemDescriptorType.hpp>
#include <bedrock/protocol/types/hud/LoadingScreenType.hpp>
#include <bedrock/protocol/types/MatchmakingState.hpp>
#include <bedrock/protocol/types/MovementEffectType.hpp>
#include <bedrock/protocol/types/NoiseAlignmentType.hpp>
#include <bedrock/protocol/types/OverrideUpdateType.hpp>
#include <bedrock/protocol/types/PackSettingType.hpp>
#include <bedrock/protocol/types/skin/PersonaSkinPieceType.hpp>
#include <bedrock/protocol/types/PlayMode.hpp>
#include <bedrock/protocol/types/PlayerLocationType.hpp>
#include <bedrock/protocol/types/PlayerPermissions.hpp>
#include <bedrock/protocol/types/inventory/PredictedResult.hpp>
#include <bedrock/protocol/types/shape/PrimitiveShapeType.hpp>
#include <bedrock/protocol/types/recipe/RecipeUnlockingContext.hpp>
#include <bedrock/protocol/types/ResourcePackClientResponseStatus.hpp>
#include <bedrock/protocol/types/resourcepacks/ResourcePackType.hpp>
#include <bedrock/protocol/types/ScorePacketEntryAction.hpp>
#include <bedrock/protocol/types/ShowStoreOfferRedirectType.hpp>
#include <bedrock/protocol/types/skin/SkinArmSizeType.hpp>
#include <bedrock/protocol/types/sound/SoundDataEventType.hpp>
#include <bedrock/protocol/types/TextureShiftAction.hpp>
#include <bedrock/protocol/types/inventory/TriggerType.hpp>
#include <bedrock/protocol/types/TypesGenerated.hpp>
namespace bedrock::protocol {


class LegacyTelemetryEventPacket : public Packet {
public:
    static constexpr PacketIds ID = PacketIds::LegacyTelemetryEvent;

    PacketIds getId() override {
        return ID;
    }

public:
    enum class Type : int32_t {
        AchievementAwarded = 0,
        EntityInteract = 1,
        PortalBuilt = 2,
        PortalUsed = 3,
        MobKilled = 4,
        CauldronUsed = 5,
        PlayerDeath = 6,
        BossKilled = 7,
        AgentCommand = 8,
        AgentCreated = 9,
        PatternRemoved = 10,
        CommanedExecuted = 11,
        FishBucketed = 12,
        MobBorn = 13,
        PetDied = 14,
        CauldronBlockUsed = 15,
        ComposterBlockUsed = 16,
        BellBlockUsed = 17,
        ActorDefinition = 18,
        RaidUpdate = 19,
        PlayerMovementAnomaly = 20,
        PlayerMovementCorrected = 21,
        HoneyHarvested = 22,
        TargetBlockHit = 23,
        PiglinBarter = 24,
        PlayerWaxedOrUnwaxedCopper = 25,
        CodeBuilderRuntimeAction = 26,
        CodeBuilderScoreboard = 27,
        StriderRiddenInLavaInOverworld = 28,
        SneakCloseToSculkSensor = 29,
        CarefulRestoration = 30,
        ItemUsed = 31,
    };

    int64_t actorUniqueId = 0;
    Type type = Type::AchievementAwarded;
    bool usePlayerId = false;
    uint32_t variant = 0;
    std::string rawEventData;

public:
    std::string_view getName() override {
        return magic_enum::enum_name(ID);
    }

    void read(ReadOnlyBinaryStream& stream) override {
        this->actorUniqueId = stream.readActorUniqueID().value_or(0);
        this->type = static_cast<Type>(stream.readVarInt().value_or(0));
        this->usePlayerId = stream.readBool().value_or(false);
        this->variant = stream.readUnsignedVarInt().value_or(0);
        const auto start = stream.position();
        this->readPayload(stream);
        this->rawEventData = stream.data().substr(start, stream.position() - start);
    }

    void write(BinaryStream& stream) override {
        ReadOnlyBinaryStream payload(this->rawEventData);
        this->readPayload(payload);
        if (!payload.fullyRead())
            throw std::invalid_argument("Invalid telemetry event data");

        stream.writeActorUniqueID(this->actorUniqueId);
        stream.writeVarInt(this->type);
        stream.writeBool(this->usePlayerId);
        stream.writeUnsignedVarInt(this->variant);
        stream.writeBuffer(this->rawEventData);
    }

private:
    // The payload ordinal is distinct from the event type. Keep its exact bytes after checking the field boundaries.
    void readPayload(ReadOnlyBinaryStream& stream) const {
        switch (this->variant) {
            case 0: // Achievement
                stream.readUnsignedByte();
                break;
            case 1: // Interaction
                stream.readActorUniqueID();
                stream.readUnsignedByte();
                stream.readVarInt();
                stream.readVarInt();
                stream.readUnsignedByte();
                break;
            case 2: // Portal created
            case 15: // Target block hit
            case 17: // Waxed or unwaxed copper
                stream.readVarInt();
                break;
            case 3: // Portal used
                stream.readVarInt();
                stream.readVarInt();
                break;
            case 4: // Mob killed
                stream.readActorUniqueID();
                stream.readActorUniqueID();
                stream.readVarInt();
                stream.readVarInt();
                stream.readVarInt();
                stream.readStringView();
                break;
            case 5: // Cauldron used
                stream.readUnsignedVarInt();
                stream.readShort();
                stream.readShort();
                break;
            case 6: // Player died
                stream.readVarInt();
                stream.readVarInt();
                stream.readVarInt();
                stream.readBool();
                break;
            case 7: // Boss killed
                stream.readActorUniqueID();
                stream.readVarInt();
                stream.readVarInt();
                break;
            case 8: // Slash command
                stream.readVarInt();
                stream.readVarInt();
                stream.readStringView();
                stream.readStringView();
                break;
            case 9: // Mob born
                stream.readVarInt();
                stream.readVarInt();
                stream.readUnsignedByte();
                break;
            case 10: // Cauldron interaction
            case 11: // Composter interaction
                stream.readUnsignedByte();
                stream.readShort();
                break;
            case 12: // Bell used
                stream.readShort();
                break;
            case 13: // Actor definition
            case 18: // Code builder action
                stream.readStringView();
                break;
            case 14: // Raid update
                stream.readVarInt();
                stream.readVarInt();
                stream.readBool();
                break;
            case 16: // Piglin barter
                stream.readVarInt();
                stream.readBool();
                break;
            case 19: // Code builder scoreboard
                stream.readStringView();
                stream.readVarInt();
                break;
            case 20: // Item used
                stream.readShort();
                stream.readInt();
                stream.readInt();
                stream.readInt();
                break;
            case 21: // Empty
                break;
            default:
                stream.markOverflowed();
        }
    }
};

} // namespace bedrock::protocol
