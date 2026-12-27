#pragma once

#include <array>
#include <cstdint>
#include <exception>
#include <optional>
#include <string>
#include <vector>
#include <bedrock/protocol/PacketIds.hpp>
#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <bedrock/protocol/pool/PacketPool.hpp>
using namespace bedrock::protocol;

namespace generated_packet_tests {

template <typename Expect>
void run(Expect&& expect) {
    PacketPool::setup();
    constexpr std::array packetIds{
        PacketIds::Login,
        PacketIds::PlayStatus,
        PacketIds::ServerToClientHandshake,
        PacketIds::ClientToServerHandshake,
        PacketIds::Disconnect,
        PacketIds::ResourcePacksInfo,
        PacketIds::ResourcePackStack,
        PacketIds::ResourcePackClientResponse,
        PacketIds::Text,
        PacketIds::SetTime,
        PacketIds::StartGame,
        PacketIds::AddPlayer,
        PacketIds::AddActor,
        PacketIds::RemoveActor,
        PacketIds::AddItemActor,
        PacketIds::ServerPlayerPostMovePosition,
        PacketIds::TakeItemActor,
        PacketIds::MoveActorAbsolute,
        PacketIds::MovePlayer,
        PacketIds::UpdateBlock,
        PacketIds::AddPainting,
        PacketIds::LevelEvent,
        PacketIds::BlockEvent,
        PacketIds::ActorEvent,
        PacketIds::MobEffect,
        PacketIds::UpdateAttributes,
        PacketIds::InventoryTransaction,
        PacketIds::MobEquipment,
        PacketIds::MobArmorEquipment,
        PacketIds::Interact,
        PacketIds::BlockPickRequest,
        PacketIds::ActorPickRequest,
        PacketIds::PlayerAction,
        PacketIds::HurtArmor,
        PacketIds::SetActorData,
        PacketIds::SetActorMotion,
        PacketIds::SetActorLink,
        PacketIds::SetHealth,
        PacketIds::SetSpawnPosition,
        PacketIds::Animate,
        PacketIds::Respawn,
        PacketIds::ContainerOpen,
        PacketIds::ContainerClose,
        PacketIds::PlayerHotbar,
        PacketIds::InventoryContent,
        PacketIds::InventorySlot,
        PacketIds::ContainerSetData,
        PacketIds::CraftingData,
        PacketIds::GuiDataPickItem,
        PacketIds::BlockActorData,
        PacketIds::LevelChunk,
        PacketIds::SetCommandsEnabled,
        PacketIds::SetDifficulty,
        PacketIds::ChangeDimension,
        PacketIds::SetPlayerGameType,
        PacketIds::PlayerList,
        PacketIds::SimpleEvent,
        PacketIds::LegacyTelemetryEvent,
        PacketIds::SpawnExperienceOrb,
        PacketIds::ClientboundMapItemData,
        PacketIds::MapInfoRequest,
        PacketIds::RequestChunkRadius,
        PacketIds::ChunkRadiusUpdated,
        PacketIds::GameRulesChanged,
        PacketIds::Camera,
        PacketIds::BossEvent,
        PacketIds::ShowCredits,
        PacketIds::AvailableCommands,
        PacketIds::CommandRequest,
        PacketIds::CommandBlockUpdate,
        PacketIds::CommandOutput,
        PacketIds::UpdateTrade,
        PacketIds::UpdateEquip,
        PacketIds::ResourcePackDataInfo,
        PacketIds::ResourcePackChunkData,
        PacketIds::ResourcePackChunkRequest,
        PacketIds::Transfer,
        PacketIds::PlaySound,
        PacketIds::StopSound,
        PacketIds::SetTitle,
        PacketIds::AddBehaviorTree,
        PacketIds::StructureBlockUpdate,
        PacketIds::ShowStoreOffer,
        PacketIds::PurchaseReceipt,
        PacketIds::PlayerSkin,
        PacketIds::SubClientLogin,
        PacketIds::AutomationClientConnect,
        PacketIds::SetLastHurtBy,
        PacketIds::BookEdit,
        PacketIds::NpcRequest,
        PacketIds::PhotoTransfer,
        PacketIds::ModalFormRequest,
        PacketIds::ModalFormResponse,
        PacketIds::ServerSettingsRequest,
        PacketIds::ServerSettingsResponse,
        PacketIds::ShowProfile,
        PacketIds::SetDefaultGameType,
        PacketIds::RemoveObjective,
        PacketIds::SetDisplayObjective,
        PacketIds::SetScore,
        PacketIds::LabTable,
        PacketIds::UpdateBlockSynced,
        PacketIds::MoveActorDelta,
        PacketIds::SetScoreboardIdentity,
        PacketIds::SetLocalPlayerAsInitialized,
        PacketIds::UpdateSoftEnum,
        PacketIds::NetworkStackLatency,
        PacketIds::SpawnParticleEffect,
        PacketIds::AvailableActorIdentifiers,
        PacketIds::NetworkChunkPublisherUpdate,
        PacketIds::BiomeDefinitionList,
        PacketIds::LevelSoundEvent,
        PacketIds::LevelEventGeneric,
        PacketIds::LecternUpdate,
        PacketIds::ClientCacheStatus,
        PacketIds::OnScreenTextureAnimation,
        PacketIds::MapCreateLockedCopy,
        PacketIds::StructureTemplateDataRequest,
        PacketIds::StructureTemplateDataResponse,
        PacketIds::ClientCacheBlobStatus,
        PacketIds::ClientCacheMissResponse,
        PacketIds::EducationSettings,
        PacketIds::Emote,
        PacketIds::MultiplayerSettings,
        PacketIds::SettingsCommand,
        PacketIds::AnvilDamage,
        PacketIds::CompletedUsingItem,
        PacketIds::NetworkSettings,
        PacketIds::PlayerAuthInput,
        PacketIds::CreativeContent,
        PacketIds::PlayerEnchantOptions,
        PacketIds::ItemStackRequest,
        PacketIds::ItemStackResponse,
        PacketIds::PlayerArmorDamage,
        PacketIds::CodeBuilder,
        PacketIds::UpdatePlayerGameType,
        PacketIds::EmoteList,
        PacketIds::PositionTrackingDBServerBroadcast,
        PacketIds::PositionTrackingDBClientRequest,
        PacketIds::DebugInfo,
        PacketIds::PacketViolationWarning,
        PacketIds::MotionPredictionHints,
        PacketIds::AnimateEntity,
        PacketIds::CameraShake,
        PacketIds::PlayerFog,
        PacketIds::CorrectPlayerMovePrediction,
        PacketIds::ItemRegistry,
        PacketIds::ClientboundDebugRenderer,
        PacketIds::SyncActorProperty,
        PacketIds::AddVolumeEntity,
        PacketIds::RemoveVolumeEntity,
        PacketIds::SimulationType,
        PacketIds::NpcDialogue,
        PacketIds::EduUriResource,
        PacketIds::CreatePhoto,
        PacketIds::UpdateSubChunkBlocks,
        PacketIds::SubChunk,
        PacketIds::SubChunkRequest,
        PacketIds::PlayerStartItemCooldown,
        PacketIds::ScriptMessage,
        PacketIds::CodeBuilderSource,
        PacketIds::TickingAreasLoadStatus,
        PacketIds::DimensionData,
        PacketIds::AgentActionEvent,
        PacketIds::ChangeMobProperty,
        PacketIds::LessonProgress,
        PacketIds::RequestAbility,
        PacketIds::RequestPermissions,
        PacketIds::ToastRequest,
        PacketIds::UpdateAbilities,
        PacketIds::UpdateAdventureSettings,
        PacketIds::DeathInfo,
        PacketIds::EditorNetwork,
        PacketIds::FeatureRegistry,
        PacketIds::ServerStats,
        PacketIds::RequestNetworkSettings,
        PacketIds::GameTestRequest,
        PacketIds::GameTestResults,
        PacketIds::UpdateClientInputLocks,
        PacketIds::CameraPresets,
        PacketIds::UnlockedRecipes,
        PacketIds::CameraInstruction,
        PacketIds::TrimData,
        PacketIds::OpenSign,
        PacketIds::AgentAnimation,
        PacketIds::RefreshEntitlements,
        PacketIds::PlayerToggleCrafterSlotRequest,
        PacketIds::SetPlayerInventoryOptions,
        PacketIds::SetHud,
        PacketIds::AwardAchievement,
        PacketIds::ClientboundCloseForm,
        PacketIds::ServerboundLoadingScreen,
        PacketIds::JigsawStructureData,
        PacketIds::CurrentStructureFeature,
        PacketIds::ServerboundDiagnostics,
        PacketIds::CameraAimAssist,
        PacketIds::ContainerRegistryCleanup,
        PacketIds::MovementEffect,
        PacketIds::CameraAimAssistPresets,
        PacketIds::ClientCameraAimAssist,
        PacketIds::ClientMovementPredictionSync,
        PacketIds::UpdateClientOptions,
        PacketIds::PlayerVideoCapture,
        PacketIds::PlayerUpdateEntityOverrides,
        PacketIds::PlayerLocation,
        PacketIds::ClientboundControlSchemeSet,
        PacketIds::PrimitiveShapes,
        PacketIds::ServerboundPackSettingChange,
        PacketIds::ClientboundDataStore,
        PacketIds::GraphicsOverrideParameter,
        PacketIds::ServerboundDataStore,
        PacketIds::ClientboundDataDrivenUIShowScreen,
        PacketIds::ClientboundDataDrivenUICloseScreen,
        PacketIds::ClientboundDataDrivenUIReload,
        PacketIds::ClientboundTextureShift,
        PacketIds::VoxelShapes,
        PacketIds::CameraSpline,
        PacketIds::CameraAimAssistActorPriority,
        PacketIds::ResourcePacksReadyForValidation,
        PacketIds::LocatorBar,
        PacketIds::PartyChanged,
        PacketIds::ServerboundDataDrivenScreenClosed,
        PacketIds::SyncWorldClocks,
        PacketIds::ClientboundAttributeLayerSync,
        PacketIds::ServerStoreInfo,
        PacketIds::ServerPresenceInfo,
        PacketIds::ClientboundUpdateSoundData,
        PacketIds::SendPartyDestinationCookie,
        PacketIds::PartyDestinationCookieResponse,
        PacketIds::SetPlayerFurnaceOptions,
        PacketIds::RecordStarted,
        PacketIds::ClientboundMatchmakingState,
        PacketIds::ServerboundStonecutterSetRecipe,
        PacketIds::ClientboundStonecutterSetRecipe,
        PacketIds::ServerboundMatchmakingCancel,
        PacketIds::SetPassengerOfBlock,
        PacketIds::ServerboundCursorItemDrag,
        PacketIds::ClientboundPlayAudioContent,
        PacketIds::ServerboundRegisterAudioContent,
        PacketIds::Chat,
        PacketIds::ServerboundRequestOnlineMusicPlayback,
        PacketIds::ClientboundOnlineMusicPlaybackResponse,
        PacketIds::PlayerToggleArmorVisibilityRequest,
        PacketIds::ClientboundMusicPlaybackFailure,
        PacketIds::VirtualContainerOpen,
        PacketIds::VirtualContainerClose,
    };

    const auto fixtures = [](PacketIds id) -> std::vector<std::string> {
        const std::string emptyCompound("\x0a\x00\x00", 3);
        switch (id) {
            case PacketIds::StartGame:
                return {std::string(125, '\0') + emptyCompound + std::string(32, '\0')};
            case PacketIds::BlockActorData:
                return {std::string(3, '\0') + emptyCompound};
            case PacketIds::UpdateTrade:
                return {std::string(9, '\0') + emptyCompound};
            case PacketIds::UpdateEquip:
                return {std::string(4, '\0') + emptyCompound};
            case PacketIds::AvailableActorIdentifiers:
                return {std::string("\x0a\x00\x09\x06" "idlist" "\x0a\x00\x00", 13)};
            case PacketIds::JigsawStructureData:
            case PacketIds::SyncActorProperty:
                return {emptyCompound};
            case PacketIds::PositionTrackingDBServerBroadcast:
                return {std::string(2, '\0') + emptyCompound};
            case PacketIds::AddVolumeEntity:
                return {std::string(1, '\0') + emptyCompound + std::string(10, '\0')};
            case PacketIds::ClientboundOnlineMusicPlaybackResponse:
                return {std::string("\x00\x00\x00\x00\x08" "notfound\x00\x00", 15)};
            case PacketIds::ResourcePackClientResponse: return {std::string("\x00\x06" "cancel", 8)};
            default: return {};
        }
    };
    for (const auto id : packetIds) {
        const auto packetName = std::string("packet ") + std::to_string(static_cast<int>(id));
        const auto packet = PacketPool::createPacket(id);
        expect(packet != nullptr, std::string(packetName) + ": packet was not registered");
        if (!packet) {
            continue;
        }
        expect(packet->getId() == id, std::string(packetName) + ": packet has the wrong ID");

        bool roundtripSucceeded = false;
        auto inputs = fixtures(id);
        for (const auto fill : std::array<uint8_t, 5>{0, 1, 2, 9, 17}) {
            inputs.emplace_back(4096, static_cast<char>(fill));
        }
        for (const auto& fixture : inputs) {
            const auto candidate = PacketPool::createPacket(id);
            ReadOnlyBinaryStream input(fixture);
            try {
                candidate->read(input);
                if (input.hasOverflowed()) {
                    continue;
                }
                BinaryStream output;
                candidate->write(output);
                const auto decoded = PacketPool::createPacket(id);
                ReadOnlyBinaryStream check(output.getBuffer());
                decoded->read(check);
                if (!check.fullyRead())
                    continue;

                BinaryStream repeated;
                decoded->write(repeated);
                if (repeated.getBuffer() != output.getBuffer())
                    continue;

                roundtripSucceeded = true;
                break;
            } catch (const std::bad_optional_access&) {
                expect(false, std::string(packetName) + ": read raised std::bad_optional_access");
            } catch (const std::exception&) {
            } catch (...) {
            }
        }
        expect(roundtripSucceeded, std::string(packetName) + ": no fixture could be decoded and encoded");
    }
}

} // namespace generated_packet_tests
