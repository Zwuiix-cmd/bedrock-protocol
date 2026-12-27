#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <magic_enum/magic_enum.hpp>
#include <nlohmann/json.hpp>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <bedrock/protocol/types/skin/SkinArmSizeType.hpp>
#include <bedrock/protocol/types/skin/SkinImage.hpp>
#include <bedrock/protocol/types/skin/PersonaPieceTintColor.hpp>
#include <bedrock/protocol/types/skin/PersonaSkinPiece.hpp>
#include <bedrock/protocol/types/skin/SkinAnimation.hpp>
namespace bedrock::protocol {


class SkinData {
public:
    enum class TrustedSkinFlag : uint8_t {
        Unset = 0,
        False = 1,
        True = 2,
    };

    uint32_t skinColor;
    std::shared_ptr<SkinImage> capeImage;
    std::string fullSkinId;
    std::string skinId;
    std::string resourcePatch;
    std::shared_ptr<SkinImage> skinImage;
    std::vector<std::shared_ptr<SkinAnimation>> animations;
    std::string geometryDataJson = "{}";
    std::string geometryDataEngineVersion = "1.26.70";
    std::string animationData;
    std::string capeId;
    SkinArmSizeType armSize = SkinArmSizeType::Slim;
    std::vector<std::shared_ptr<PersonaSkinPiece>> personaPieces;
    std::vector<std::shared_ptr<PersonaPieceTintColor>> pieceTintColors;
    TrustedSkinFlag trustedSkinFlag = TrustedSkinFlag::True;
    bool premium = false;
    bool persona = false;
    bool personaCapeOnClassic = false;
    bool isPrimaryUser = true;
    bool override = true;
    std::string profileHash;

    SkinData() = default;
    explicit SkinData(
        const std::string& skinIdValue,
        const std::string& resourcePatchValue,
        const std::shared_ptr<SkinImage>& skinImageValue,
        const std::vector<std::shared_ptr<SkinAnimation>>& animationsValue,
        const std::shared_ptr<SkinImage>& capeImageValue,
        const std::string& geometryDataJsonValue,
        const std::string& geometryDataEngineVersionValue,
        const std::string& animationDataValue,
        const std::string& capeIdValue,
        const std::string& fullSkinIdValue,
        const SkinArmSizeType& armSizeValue,
        const uint32_t& skinColorValue,
        const std::vector<std::shared_ptr<PersonaSkinPiece>>& personaPiecesValue,
        const std::vector<std::shared_ptr<PersonaPieceTintColor>>& pieceTintColorsValue,
        const TrustedSkinFlag& trustedSkinFlagValue,
        const bool& premiumValue,
        const bool& personaValue,
        const bool& personaCapeOnClassicValue,
        const bool& isPrimaryUserValue,
        const bool& overrideValue,
        const std::string& profileHashValue
    ) :
        skinId(skinIdValue),
        resourcePatch(resourcePatchValue),
        skinImage(skinImageValue),
        animations(animationsValue),
        capeImage(capeImageValue),
        geometryDataJson(geometryDataJsonValue),
        geometryDataEngineVersion(geometryDataEngineVersionValue),
        animationData(animationDataValue),
        capeId(capeIdValue),
        fullSkinId(fullSkinIdValue),
        armSize(armSizeValue),
        skinColor(skinColorValue),
        personaPieces(personaPiecesValue),
        pieceTintColors(pieceTintColorsValue),
        trustedSkinFlag(trustedSkinFlagValue),
        premium(premiumValue),
        persona(personaValue),
        personaCapeOnClassic(personaCapeOnClassicValue),
        isPrimaryUser(isPrimaryUserValue),
        override(overrideValue),
        profileHash(profileHashValue) {

    }

    virtual void read(ReadOnlyBinaryStream& stream);

    virtual void write(BinaryStream& stream) const;

private:
    [[nodiscard]] static bool isValidAppearanceJson(const std::string& value) {
        return value.empty() || (value.find('\0') == std::string::npos && nlohmann::json::accept(value));
    }
};

inline void SkinData::read(ReadOnlyBinaryStream& stream) {
        skinId = stream.readString().value_or("");
        resourcePatch = stream.readString().value_or("");
        if (!isValidAppearanceJson(this->resourcePatch)) {
            stream.markOverflowed();
            return;
        }

        skinImage = std::make_shared<SkinImage>();
        skinImage->read(stream);
        if (stream.hasOverflowed())
            return;

        animations = stream.readObjectList<SkinAnimation>();
        if (stream.hasOverflowed())
            return;

        capeImage = std::make_shared<SkinImage>();
        capeImage->read(stream);
        if (stream.hasOverflowed())
            return;

        geometryDataJson = stream.readString().value_or("");
        if (!isValidAppearanceJson(this->geometryDataJson)) {
            stream.markOverflowed();
            return;
        }

        geometryDataEngineVersion = stream.readString().value_or("");
        animationData = stream.readString().value_or("");
        capeId = stream.readString().value_or("");
        fullSkinId = stream.readString().value_or("");
        armSize = magic_enum::enum_cast<SkinArmSizeType>(
            stream.readUnsignedByte().value_or(0)
        ).value_or(SkinArmSizeType::Slim);
        skinColor = stream.readUnsignedInt().value_or(0);
        personaPieces = stream.readObjectList<PersonaSkinPiece>();
        pieceTintColors = stream.readObjectList<PersonaPieceTintColor>();

        premium = stream.readBool().value_or(false);
        persona = stream.readBool().value_or(false);
        personaCapeOnClassic = stream.readBool().value_or(false);
        isPrimaryUser = stream.readBool().value_or(false);
        override = stream.readBool().value_or(false);
        const auto trust = stream.readString().value_or("");
        this->trustedSkinFlag = magic_enum::enum_cast<TrustedSkinFlag>(trust, magic_enum::case_insensitive)
                                    .value_or(TrustedSkinFlag::Unset);
        profileHash = stream.readString().value_or("");
}

inline void SkinData::write(BinaryStream& stream) const {
        if (!isValidAppearanceJson(this->resourcePatch) || !isValidAppearanceJson(this->geometryDataJson))
            throw std::invalid_argument("Invalid skin appearance JSON");

        stream.writeString(skinId);
        stream.writeString(resourcePatch);
        skinImage->write(stream);
        stream.writeList(animations, [&](const auto& item) {
            item->write(stream);
        });
        capeImage->write(stream);
        stream.writeString(geometryDataJson);
        stream.writeString(geometryDataEngineVersion);
        stream.writeString(animationData);
        stream.writeString(capeId);
        stream.writeString(fullSkinId);
        stream.writeUnsignedByte(magic_enum::enum_integer(armSize));
        stream.writeUnsignedInt(skinColor);
        stream.writeList(personaPieces, [&](const auto& item) {
            item->write(stream);
        });
        stream.writeList(pieceTintColors, [&](const auto& item) {
            item->write(stream);
        });

        stream.writeBool(premium);
        stream.writeBool(persona);
        stream.writeBool(personaCapeOnClassic);
        stream.writeBool(isPrimaryUser);
        stream.writeBool(override);
        stream.writeString(magic_enum::enum_name(trustedSkinFlag));
        stream.writeString(profileHash);
}

} // namespace bedrock::protocol
