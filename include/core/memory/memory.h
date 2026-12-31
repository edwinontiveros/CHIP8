#pragma once

#ifndef CHIP8_CORE_MEMORY_H
#define CHIP8_CORE_MEMORY_H 1

#include "fontset.h"

#include <span>
#include <utility>

#include <type_traits>

#include "types/chip8_types.h"

namespace chip8::core::memory
{
    namespace types = chip8::types;

    namespace constants
    {
        inline constexpr std::size_t    MEMORY_SIZE  = 1024 * 4;
        inline constexpr types::Address MEMORY_BEGIN = 0x0000;
        inline constexpr types::Address MEMORY_END   = MEMORY_SIZE - 1;

        static_assert(MEMORY_SIZE == 4096, "CHIP8 spec defines total memory size as 4KB.");
        static_assert(MEMORY_BEGIN == 0x0000 && MEMORY_END == 0x0FFF,
                      "CHIP8 spec defines total addressable memory within 0x0000 - 0x0FFF");

        inline constexpr std::size_t    INTERPRETER_SIZE  = 432;
        inline constexpr types::Address INTERPRETER_BEGIN = 0x0050;
        inline constexpr types::Address INTERPRETER_END =
            (INTERPRETER_BEGIN + INTERPRETER_SIZE) - 1;

        static_assert(INTERPRETER_SIZE == 432,
                      "CHIP8 spec defines reserved interpreter memory to be 432 bytes");
        static_assert(INTERPRETER_BEGIN == 0x0050 && INTERPRETER_END == 0x01FF,
                      "CHIP8 spec defines reserved interpreter memory within 0x0050 - 0x01FF");

        inline constexpr std::size_t    RAM_SIZE  = 3584;
        inline constexpr types::Address RAM_BEGIN = 0x0200;
        inline constexpr types::Address RAM_END   = (RAM_BEGIN + RAM_SIZE) - 1;

        static_assert(RAM_SIZE == 3584, "CHIP8 spec defines max ram size as 3584 bytes");
        static_assert(RAM_BEGIN == 0x0200 && RAM_END == 0x0FFF,
                      "CHIP8 spec defines ram addressable space within 0x0200 - 0x0FFF");
    }  // namespace constants

    template<std::size_t size>
    using MemoryStorage = types::Storage<types::Byte, size>;

    using MemorySpan      = std::span<types::Byte>;
    using ConstMemorySpan = std::span<const types::Byte>;
    using MemoryRange     = std::pair<types::Address, std::size_t>;

    enum class MemoryRegion : std::size_t
    {
        FONTSET,
        INTERPRETER_RESERVED,
        RAM,
        MEMORY_DUMP
    };

    static constexpr MemoryRange region_bounds(const MemoryRegion& region) noexcept {
        switch (region) {
            using enum MemoryRegion;
            case FONTSET:
                return {fontset::constants::FONTSET_BEGIN, fontset::constants::FONTSET_SIZE - 1};
            case INTERPRETER_RESERVED:
                return {constants::INTERPRETER_BEGIN, constants::INTERPRETER_SIZE - 1};
            case RAM        : return {constants::RAM_BEGIN, constants::RAM_SIZE - 1};
            case MEMORY_DUMP: return {constants::MEMORY_BEGIN, constants::MEMORY_SIZE - 1};
            default         : return {};
        }
    }

    template<typename T>
    concept DataType = std::is_same_v<T, types::Word> || std::is_same_v<T, types::Byte>;

    class Memory final
    {
        static void validate_address(const MemoryRange& range);

    public:
        void initialize_memory() noexcept;
        void clear() noexcept;

        template<DataType T>
        [[nodiscard]]
        T read(types::Address address) const;

        template<DataType T> void write(types::Address address, T value);

        [[nodiscard]]
        ConstMemorySpan fontset_region() const;
        [[nodiscard]]
        MemorySpan fontset_region();

        [[nodiscard]]
        ConstMemorySpan interpreter_reserved() const;
        [[nodiscard]]
        MemorySpan interpreter_reserved();

        [[nodiscard]]
        ConstMemorySpan ram() const;
        [[nodiscard]]
        MemorySpan ram();

        [[nodiscard]]
        ConstMemorySpan dump() const;

    private:
        MemoryStorage<constants::MEMORY_SIZE> m_data {};

        [[nodiscard]]
        ConstMemorySpan span(const MemoryRange& range) const;
        [[nodiscard]]
        MemorySpan span(const MemoryRange& range);

        [[nodiscard]]
        ConstMemorySpan region(MemoryRegion region) const;
        [[nodiscard]]
        MemorySpan region(MemoryRegion region);
    };

    template<>
    [[nodiscard]]
    types::Byte Memory::read<types::Byte>(types::Address address) const;

    template<>
    [[nodiscard]]
    types::Word Memory::read<types::Word>(types::Address address) const;

    template<>
    void Memory::write<types::Byte>(types::Address address, types::Byte value);

    template<>
    void Memory::write<types::Word>(types::Address address, types::Word value);

}  // namespace chip8::core::memory

#endif  // !CHIP8_CORE_MEMORY_H

