#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <stdexcept>
#include <string>

#include <bedrock/protocol/types/inventory/stackrequest/ItemStackRequestAction.hpp>
namespace bedrock::protocol {


class CraftReservedStackRequestAction : public ItemStackRequestAction {
public:
    static constexpr int64_t ID = 16;

    std::string reservedId;
    uint8_t numCrafts;

    CraftReservedStackRequestAction() = default;
    virtual ~CraftReservedStackRequestAction() = default;
    explicit CraftReservedStackRequestAction(const std::string& reservedIdValue, const uint8_t& numCraftsValue) : reservedId(reservedIdValue), numCrafts(numCraftsValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        const auto track = stream.readStringView();
        if (!track || track->size() > MaxTrackLength) {
            stream.markOverflowed();
            return;
        }

        this->reservedId.assign(*track);
        this->numCrafts = readCount(stream, Count::Crafts);
    }

    void write(BinaryStream& stream) const override {
        if (this->reservedId.size() > MaxTrackLength)
            throw std::invalid_argument("Disc press track ID exceeds 256 bytes");

        stream.writeString(this->reservedId);
        writeCount(stream, this->numCrafts, Count::Crafts);
    }

private:
    static constexpr uint32_t MaxTrackLength = 256;
};

} // namespace bedrock::protocol
