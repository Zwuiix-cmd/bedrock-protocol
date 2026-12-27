#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>

#include <bedrock/protocol/types/ddui/update/DataStoreUpdateValue.hpp>
#include <bedrock/protocol/types/ddui/update/BoolDataStoreUpdateValue.hpp>
#include <bedrock/protocol/types/ddui/update/DoubleDataStoreUpdateValue.hpp>
#include <bedrock/protocol/types/ddui/update/StringDataStoreUpdateValue.hpp>
#include <bedrock/protocol/types/ddui/DataStoreOperation.hpp>
namespace bedrock::protocol {


class DataStoreUpdate : public DataStoreOperation {
public:
    static constexpr int64_t ID = 0;

    std::string name;
    std::shared_ptr<DataStoreUpdateValue> data;
    uint32_t updateCount = 0;

    DataStoreUpdate() = default;
    virtual ~DataStoreUpdate() = default;
    explicit DataStoreUpdate(
        const std::string& nameValue,
        const std::shared_ptr<DataStoreUpdateValue>& dataValue,
        const uint32_t& updateCountValue
    ) :
        name(nameValue),
        data(dataValue),
        updateCount(updateCountValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->name = stream.readString().value_or("");
        this->data = DataStoreUpdateValue::create(stream);
        if (!this->data) {
            stream.markOverflowed();
            return;
        }
        this->updateCount = stream.readUnsignedInt().value_or(0);
    }

    void write(BinaryStream& stream) const override {
        if (!this->data)
            throw std::invalid_argument("DataStoreUpdate has no data");

        stream.writeString(this->name);
        stream.writeUnsignedVarInt(this->data->getTypeId());
        this->data->write(stream);
        stream.writeUnsignedInt(this->updateCount);
    }
};

} // namespace bedrock::protocol
