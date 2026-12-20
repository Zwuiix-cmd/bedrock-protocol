#pragma once

#include <magic_enum/magic_enum.hpp>
#include <string_view>
#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/PacketIds.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

namespace bedrock::protocol {


class Packet {
public:
    static constexpr PacketIds ID = PacketIds::Unknown;

public:
    virtual ~Packet() = default;
    virtual std::string_view getName() = 0;
    virtual PacketIds getId() = 0;

    template <typename T>
    [[nodiscard]] T* tryAs() {
        return getId() == T::ID ? dynamic_cast<T*>(this) : nullptr;
    }

    virtual void write(BinaryStream& stream) = 0;
    virtual void read(ReadOnlyBinaryStream& stream) = 0;
};

} // namespace bedrock::protocol
