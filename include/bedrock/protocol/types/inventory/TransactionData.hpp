#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

#include <bedrock/protocol/types/inventory/NetworkInventoryAction.hpp>
namespace bedrock::protocol {


class TransactionData {
public:
    std::vector<std::shared_ptr<NetworkInventoryAction>> actions;

    TransactionData() = default;
    virtual ~TransactionData() = default;

    virtual int32_t getTypeId() const = 0;
    virtual void read(ReadOnlyBinaryStream& stream) = 0;
    virtual void write(BinaryStream& stream) const = 0;

    static std::shared_ptr<TransactionData> create(ReadOnlyBinaryStream& stream);

protected:
    void readActions(ReadOnlyBinaryStream& stream) {
        this->actions = stream.readList([&]() {
            return stream.readObject<NetworkInventoryAction>();
        }, MaxActions);
    }

    void writeActions(BinaryStream& stream) const {
        stream.writeList(this->actions, [&](const auto& action) {
            if (!action)
                throw std::invalid_argument("Missing inventory transaction action");

            action->write(stream);
        }, MaxActions);
    }

private:
    static constexpr uint32_t MaxActions = 100;
};

} // namespace bedrock::protocol
