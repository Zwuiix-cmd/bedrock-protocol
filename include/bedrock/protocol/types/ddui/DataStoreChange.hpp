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


class DataStoreChange : public DataStoreOperation {
public:
    static constexpr int64_t ID = 1;

    std::string name;
    uint32_t updateCount = 0;
    std::shared_ptr<DataStoreUpdateValue> data;

    DataStoreChange() = default;
    virtual ~DataStoreChange() = default;
    explicit DataStoreChange(
        const std::string& nameValue,
        const uint32_t& updateCountValue,
        const std::shared_ptr<DataStoreUpdateValue>& dataValue
    ) :
        name(nameValue),
        updateCount(updateCountValue),
        data(dataValue) {}

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->name = stream.readString().value_or("");
        this->updateCount = stream.readUnsignedInt().value_or(0);
        this->data = DataStoreUpdateValue::create(stream);
        if (!this->data)
            stream.markOverflowed();
    }

    void write(BinaryStream& stream) const override {
        if (!this->data)
            throw std::invalid_argument("DataStoreChange has no data");

        stream.writeString(this->name);
        stream.writeUnsignedInt(this->updateCount);
        stream.writeUnsignedVarInt(this->data->getTypeId());
        this->data->write(stream);
    }
};

} // namespace bedrock::protocol
