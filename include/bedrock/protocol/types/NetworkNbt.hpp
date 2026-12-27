#pragma once


#include <bedrock/protocol/io/BinaryStream.hpp>
#include <bedrock/protocol/io/ReadOnlyBinaryStream.hpp>

#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace bedrock::protocol {

enum class NbtTagType : uint8_t {
    End = 0,
    Byte = 1,
    Short = 2,
    Int = 3,
    Long = 4,
    Float = 5,
    Double = 6,
    ByteArray = 7,
    String = 8,
    List = 9,
    Compound = 10,
    IntArray = 11,
    LongArray = 12,
};

class NbtTag {
public:
    virtual ~NbtTag() = default;
    [[nodiscard]] virtual NbtTagType getType() const noexcept = 0;
    [[nodiscard]] virtual std::unique_ptr<NbtTag> clone() const = 0;
};

class ByteTag : public NbtTag {
public:
    int8_t value = 0;

    ByteTag() = default;
    explicit ByteTag(int8_t value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Byte; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<ByteTag>(*this); }
};

class ShortTag : public NbtTag {
public:
    int16_t value = 0;

    ShortTag() = default;
    explicit ShortTag(int16_t value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Short; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<ShortTag>(*this); }
};

class IntTag : public NbtTag {
public:
    int32_t value = 0;

    IntTag() = default;
    explicit IntTag(int32_t value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Int; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<IntTag>(*this); }
};

class LongTag : public NbtTag {
public:
    int64_t value = 0;

    LongTag() = default;
    explicit LongTag(int64_t value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Long; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<LongTag>(*this); }
};

class FloatTag : public NbtTag {
public:
    float value = 0.0f;

    FloatTag() = default;
    explicit FloatTag(float value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Float; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<FloatTag>(*this); }
};

class DoubleTag : public NbtTag {
public:
    double value = 0.0;

    DoubleTag() = default;
    explicit DoubleTag(double value) : value(value) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Double; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<DoubleTag>(*this); }
};

class ByteArrayTag : public NbtTag {
public:
    std::vector<int8_t> value;
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::ByteArray; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<ByteArrayTag>(*this); }
};

class StringTag : public NbtTag {
public:
    std::string value;

    StringTag() = default;
    explicit StringTag(std::string value) : value(std::move(value)) {}
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::String; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<StringTag>(*this); }
};

class IntArrayTag : public NbtTag {
public:
    std::vector<int32_t> value;
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::IntArray; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<IntArrayTag>(*this); }
};

class LongArrayTag : public NbtTag {
public:
    std::vector<int64_t> value;
    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::LongArray; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<LongArrayTag>(*this); }
};

class ListTag : public NbtTag {
public:
    NbtTagType elementType = NbtTagType::End;
    std::vector<std::unique_ptr<NbtTag>> value;

    ListTag() = default;
    explicit ListTag(NbtTagType elementType) : elementType(elementType) {}

    ListTag(const ListTag& other) : elementType(other.elementType) {
        value.reserve(other.value.size());
        for (const auto& item : other.value) {
            value.push_back(item != nullptr ? item->clone() : nullptr);
        }
    }

    ListTag& operator=(const ListTag& other) {
        if (this == &other) return *this;
        ListTag copy(other);
        elementType = copy.elementType;
        value = std::move(copy.value);
        return *this;
    }

    ListTag(ListTag&&) noexcept = default;
    ListTag& operator=(ListTag&&) noexcept = default;

    void add(std::unique_ptr<NbtTag> item) {
        if (item == nullptr) return;
        if (elementType == NbtTagType::End) elementType = item->getType();
        if (item->getType() != elementType) {
            throw std::exception{};
        }
        value.push_back(std::move(item));
    }

    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::List; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<ListTag>(*this); }
};

class CompoundTag : public NbtTag {
public:
    std::string name;
    std::map<std::string, std::unique_ptr<NbtTag>> value;

    CompoundTag() = default;
    explicit CompoundTag(std::string name) : name(std::move(name)) {}

    CompoundTag(const CompoundTag& other)
        : name(other.name), receivedOrder(other.receivedOrder), headlessHasEnd(other.headlessHasEnd) {
        for (const auto& [key, tag] : other.value) {
            value.emplace(key, tag != nullptr ? tag->clone() : nullptr);
        }
    }

    CompoundTag& operator=(const CompoundTag& other) {
        if (this == &other) return *this;
        CompoundTag copy(other);
        return *this = std::move(copy);
    }

    CompoundTag(CompoundTag&&) noexcept = default;
    CompoundTag& operator=(CompoundTag&&) noexcept = default;

    void set(std::string key, std::unique_ptr<NbtTag> tag) {
        if (tag == nullptr) {
            value.erase(key);
            return;
        }
        value[std::move(key)] = std::move(tag);
    }

    template <typename Tag, typename... Args>
    Tag& emplace(std::string key, Args&&... args) {
        auto tag = std::make_unique<Tag>(std::forward<Args>(args)...);
        auto* result = tag.get();
        value[std::move(key)] = std::move(tag);
        return *result;
    }

    [[nodiscard]] NbtTag* get(std::string_view key) {
        auto it = value.find(std::string(key));
        return it == value.end() ? nullptr : it->second.get();
    }

    [[nodiscard]] const NbtTag* get(std::string_view key) const {
        auto it = value.find(std::string(key));
        return it == value.end() ? nullptr : it->second.get();
    }

    template <typename Tag>
    [[nodiscard]] Tag* get(std::string_view key) { return dynamic_cast<Tag*>(get(key)); }

    template <typename Tag>
    [[nodiscard]] const Tag* get(std::string_view key) const { return dynamic_cast<const Tag*>(get(key)); }

    [[nodiscard]] NbtTagType getType() const noexcept override { return NbtTagType::Compound; }
    [[nodiscard]] std::unique_ptr<NbtTag> clone() const override { return std::make_unique<CompoundTag>(*this); }

private:
    friend class NetworkNbtSerializer;

    // Keep the public map editable. Only unsorted compounds need a separate wire order.
    std::vector<std::string> receivedOrder;
    bool headlessHasEnd = true;
};

enum class NbtFormat : uint8_t {
    Network,
    LittleEndian,
};

class NetworkNbtSerializer {
public:
    static std::shared_ptr<CompoundTag> read(ReadOnlyBinaryStream& stream, NbtFormat format = NbtFormat::Network) {
        const auto type = stream.readUnsignedByte();
        if (!type || *type != static_cast<uint8_t>(NbtTagType::Compound)) {
            stream.markOverflowed();
            return {};
        }

        auto name = readString(stream, format);
        if (!name) return {};

        auto result = std::make_shared<CompoundTag>(std::move(*name));
        if (!readCompoundPayload(stream, *result, format) || stream.hasOverflowed()) {
            stream.markOverflowed();
            return {};
        }
        return result;
    }

    static std::shared_ptr<CompoundTag> read(const std::vector<uint8_t>& encoded) {
        ReadOnlyBinaryStream stream(encoded.data(), encoded.size());
        return read(stream);
    }

    static void write(BinaryStream& stream, const std::shared_ptr<CompoundTag>& tag,
                      NbtFormat format = NbtFormat::Network) {
        if (tag != nullptr) {
            write(stream, *tag, format);
            return;
        }
        CompoundTag empty;
        write(stream, empty, format);
    }

    static void write(BinaryStream& stream, const CompoundTag& tag, NbtFormat format = NbtFormat::Network) {
        stream.writeUnsignedByte(static_cast<uint8_t>(NbtTagType::Compound));
        writeString(stream, tag.name, format);
        writeCompoundPayload(stream, tag, format);
    }

    static std::shared_ptr<CompoundTag> readHeadless(std::string_view data, NbtTagType type, std::size_t& offset) {
        if (type != NbtTagType::Compound || offset > data.size()) {
            throw std::exception{};
        }

        ReadOnlyBinaryStream stream(data.substr(offset));
        auto result = std::make_shared<CompoundTag>();
        if (!readCompoundPayload(stream, *result, NbtFormat::Network, 0, true) || stream.hasOverflowed()) {
            throw std::exception{};
        }
        offset += stream.position();
        return result;
    }

    static std::string writeHeadless(const std::shared_ptr<CompoundTag>& tag) {
        BinaryStream stream;
        if (tag != nullptr) {
            writeCompoundPayload(stream, *tag, NbtFormat::Network, 0, tag->headlessHasEnd);
        } else {
            CompoundTag empty;
            writeCompoundPayload(stream, empty);
        }
        return stream.getBuffer();
    }

private:
    // Same nesting limit as the reference LittleEndianNbtSerializer; the network format stays unlimited.
    static constexpr std::size_t MaxLittleEndianDepth = 512;

    static std::optional<std::string> readString(ReadOnlyBinaryStream& stream, NbtFormat format) {
        if (format == NbtFormat::LittleEndian)
            return stream.readStringNBT();
        return stream.readString();
    }

    static std::optional<int32_t> readInt(ReadOnlyBinaryStream& stream, NbtFormat format) {
        if (format == NbtFormat::LittleEndian)
            return stream.readInt();
        return stream.readVarInt();
    }

    static std::optional<int64_t> readLong(ReadOnlyBinaryStream& stream, NbtFormat format) {
        if (format == NbtFormat::LittleEndian)
            return stream.readLong();
        return stream.readVarLong();
    }

    static void writeString(BinaryStream& stream, const std::string& value, NbtFormat format) {
        if (format == NbtFormat::LittleEndian) {
            stream.writeStringNBT(value);
            return;
        }
        stream.writeString(value);
    }

    static void writeInt(BinaryStream& stream, int32_t value, NbtFormat format) {
        if (format == NbtFormat::LittleEndian) {
            stream.writeInt(value);
            return;
        }
        stream.writeVarInt(value);
    }

    static void writeCount(BinaryStream& stream, std::size_t count, NbtFormat format) {
        if (count > (std::numeric_limits<int32_t>::max)())
            throw std::length_error("NBT collection exceeds the signed length limit");

        writeInt(stream, static_cast<int32_t>(count), format);
    }

    static void writeLong(BinaryStream& stream, int64_t value, NbtFormat format) {
        if (format == NbtFormat::LittleEndian) {
            stream.writeLong(value);
            return;
        }
        stream.writeVarLong(value);
    }

    static bool isTooDeep(std::size_t depth, NbtFormat format) {
        return format == NbtFormat::LittleEndian && depth > MaxLittleEndianDepth;
    }

    static bool isKnownType(uint8_t type) {
        return type <= static_cast<uint8_t>(NbtTagType::LongArray);
    }

    static std::unique_ptr<NbtTag> readPayload(ReadOnlyBinaryStream& stream, NbtTagType type,
                                               NbtFormat format, std::size_t depth) {
        if (isTooDeep(depth, format))
            return nullptr;
        switch (type) {
            case NbtTagType::Byte: {
                const auto value = stream.readByte();
                return value ? std::make_unique<ByteTag>(*value) : nullptr;
            }
            case NbtTagType::Short: {
                const auto value = stream.readShort();
                return value ? std::make_unique<ShortTag>(*value) : nullptr;
            }
            case NbtTagType::Int: {
                const auto value = readInt(stream, format);
                return value ? std::make_unique<IntTag>(*value) : nullptr;
            }
            case NbtTagType::Long: {
                const auto value = readLong(stream, format);
                return value ? std::make_unique<LongTag>(*value) : nullptr;
            }
            case NbtTagType::Float: {
                const auto value = stream.readFloat();
                return value ? std::make_unique<FloatTag>(*value) : nullptr;
            }
            case NbtTagType::Double: {
                const auto value = stream.readDouble();
                return value ? std::make_unique<DoubleTag>(*value) : nullptr;
            }
            case NbtTagType::ByteArray: {
                const auto count = readInt(stream, format);
                if (!count
                    || *count < 0
                    || static_cast<std::size_t>(*count) > stream.size() - stream.position()) {
                    return nullptr;
                }
                auto result = std::make_unique<ByteArrayTag>();
                result->value.resize(static_cast<std::size_t>(*count));
                if (!stream.readBytes(result->value.data(), result->value.size())) return nullptr;
                return result;
            }
            case NbtTagType::String: {
                auto value = readString(stream, format);
                return value ? std::make_unique<StringTag>(std::move(*value)) : nullptr;
            }
            case NbtTagType::List: {
                const auto elementType = stream.readUnsignedByte();
                const auto count = readInt(stream, format);
                if (!elementType || !count || !isKnownType(*elementType) || *count < 0
                    || static_cast<std::size_t>(*count) > stream.size() - stream.position()) return nullptr;

                auto result = std::make_unique<ListTag>(static_cast<NbtTagType>(*elementType));
                if (result->elementType == NbtTagType::End && *count != 0) return nullptr;
                result->value.reserve(static_cast<std::size_t>(*count));
                for (int32_t index = 0; index < *count; ++index) {
                    auto item = readPayload(stream, result->elementType, format, depth + 1);
                    if (item == nullptr) return nullptr;
                    result->value.push_back(std::move(item));
                }
                return result;
            }
            case NbtTagType::Compound: {
                auto result = std::make_unique<CompoundTag>();
                if (!readCompoundPayload(stream, *result, format, depth))
                    return nullptr;
                return result;
            }
            case NbtTagType::IntArray: {
                const auto count = readInt(stream, format);
                if (!count || *count < 0
                    || static_cast<std::size_t>(*count) > stream.size() - stream.position()) return nullptr;
                auto result = std::make_unique<IntArrayTag>();
                result->value.reserve(static_cast<std::size_t>(*count));
                for (int32_t index = 0; index < *count; ++index) {
                    const auto value = readInt(stream, format);
                    if (!value) return nullptr;
                    result->value.push_back(*value);
                }
                return result;
            }
            case NbtTagType::LongArray: {
                const auto count = readInt(stream, format);
                if (!count || *count < 0
                    || static_cast<std::size_t>(*count) > stream.size() - stream.position()) return nullptr;
                auto result = std::make_unique<LongArrayTag>();
                result->value.reserve(static_cast<std::size_t>(*count));
                for (int32_t index = 0; index < *count; ++index) {
                    const auto value = readLong(stream, format);
                    if (!value) return nullptr;
                    result->value.push_back(*value);
                }
                return result;
            }
            case NbtTagType::End:
                return nullptr;
        }
        return nullptr;
    }

    static bool readCompoundPayload(ReadOnlyBinaryStream& stream, CompoundTag& tag,
                                    NbtFormat format = NbtFormat::Network, std::size_t depth = 0,
                                    bool headless = false) {
        while (true) {
            if (headless && stream.fullyRead()) {
                tag.headlessHasEnd = false;
                return true;
            }

            const auto type = stream.readUnsignedByte();
            if (!type || !isKnownType(*type)) return false;
            if (*type == static_cast<uint8_t>(NbtTagType::End)) return true;

            auto name = readString(stream, format);
            if (!name)
                return false;
            auto payload = readPayload(stream, static_cast<NbtTagType>(*type), format, depth + 1);
            if (!payload)
                return false;

            if (tag.receivedOrder.empty() && !tag.value.empty() && *name < tag.value.rbegin()->first) {
                tag.receivedOrder.reserve(tag.value.size() + 1);
                for (const auto& entry : tag.value)
                    tag.receivedOrder.push_back(entry.first);
            }
            if (!tag.receivedOrder.empty() && !tag.value.contains(*name))
                tag.receivedOrder.push_back(*name);

            tag.set(std::move(*name), std::move(payload));
        }
    }

    static void writePayload(BinaryStream& stream, const NbtTag& tag, NbtFormat format, std::size_t depth) {
        if (isTooDeep(depth, format))
            throw std::length_error("Item NBT nesting exceeds the supported depth");
        switch (tag.getType()) {
            case NbtTagType::Byte:
                stream.writeByte(static_cast<const ByteTag&>(tag).value);
                return;
            case NbtTagType::Short:
                stream.writeShort(static_cast<const ShortTag&>(tag).value);
                return;
            case NbtTagType::Int:
                writeInt(stream, static_cast<const IntTag&>(tag).value, format);
                return;
            case NbtTagType::Long:
                writeLong(stream, static_cast<const LongTag&>(tag).value, format);
                return;
            case NbtTagType::Float:
                stream.writeFloat(static_cast<const FloatTag&>(tag).value);
                return;
            case NbtTagType::Double:
                stream.writeDouble(static_cast<const DoubleTag&>(tag).value);
                return;
            case NbtTagType::ByteArray: {
                const auto& values = static_cast<const ByteArrayTag&>(tag).value;
                writeCount(stream, values.size(), format);
                if (!values.empty()) stream.write(values.data(), values.size());
                return;
            }
            case NbtTagType::String:
                writeString(stream, static_cast<const StringTag&>(tag).value, format);
                return;
            case NbtTagType::List: {
                const auto& list = static_cast<const ListTag&>(tag);
                auto elementType = list.elementType;
                for (const auto& item : list.value) {
                    if (!item || item->getType() == NbtTagType::End)
                        throw std::invalid_argument("Missing NBT list element");

                    if (elementType == NbtTagType::End)
                        elementType = item->getType();

                    if (item->getType() != elementType)
                        throw std::invalid_argument("Mixed NBT list types");
                }
                stream.writeUnsignedByte(static_cast<uint8_t>(elementType));
                writeCount(stream, list.value.size(), format);
                for (const auto& item : list.value) {
                    writePayload(stream, *item, format, depth + 1);
                }
                return;
            }
            case NbtTagType::Compound:
                writeCompoundPayload(stream, static_cast<const CompoundTag&>(tag), format, depth);
                return;
            case NbtTagType::IntArray: {
                const auto& values = static_cast<const IntArrayTag&>(tag).value;
                writeCount(stream, values.size(), format);
                for (const auto value : values) {
                    writeInt(stream, value, format);
                }
                return;
            }
            case NbtTagType::LongArray: {
                const auto& values = static_cast<const LongArrayTag&>(tag).value;
                writeCount(stream, values.size(), format);
                for (const auto value : values) {
                    writeLong(stream, value, format);
                }
                return;
            }
            case NbtTagType::End:
                throw std::exception{};
        }
    }

    static void writeCompoundPayload(BinaryStream& stream, const CompoundTag& tag,
                                     NbtFormat format = NbtFormat::Network, std::size_t depth = 0,
                                     bool writeEnd = true) {
        const auto writeChild = [&](const auto& entry) {
            const auto& [name, child] = entry;
            if (!child || child->getType() == NbtTagType::End)
                return;

            stream.writeUnsignedByte(static_cast<uint8_t>(child->getType()));
            writeString(stream, name, format);
            writePayload(stream, *child, format, depth + 1);
        };

        std::size_t visited = 0;
        for (const auto& name : tag.receivedOrder) {
            const auto it = tag.value.find(name);
            if (it == tag.value.end())
                continue;

            writeChild(*it);
            ++visited;
        }

        if (visited == 0) {
            for (const auto& entry : tag.value)
                writeChild(entry);
        } else if (visited < tag.value.size()) {
            const std::unordered_set<std::string_view> original(tag.receivedOrder.begin(), tag.receivedOrder.end());
            for (const auto& entry : tag.value)
                if (!original.contains(entry.first))
                    writeChild(entry);
        }

        if (writeEnd)
            stream.writeUnsignedByte(static_cast<uint8_t>(NbtTagType::End));
    }
};

} // namespace bedrock::protocol
