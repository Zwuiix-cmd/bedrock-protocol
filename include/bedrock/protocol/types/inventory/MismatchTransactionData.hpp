#pragma once

#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>
#include <cstdint>
#include <stdexcept>

#include <bedrock/protocol/types/inventory/TransactionData.hpp>
namespace bedrock::protocol {


class MismatchTransactionData : public TransactionData {
public:
    static constexpr int64_t ID = 1;


    MismatchTransactionData() = default;
    virtual ~MismatchTransactionData() = default;

    int32_t getTypeId() const override { return static_cast<int32_t>(ID); }

    void read(ReadOnlyBinaryStream& stream) override {
        this->readActions(stream);
        if (!this->actions.empty())
            stream.markOverflowed();
    }

    void write(BinaryStream& stream) const override {
        if (!this->actions.empty())
            throw std::invalid_argument("Inventory mismatch cannot contain actions");

        this->writeActions(stream);
    }
};

} // namespace bedrock::protocol
