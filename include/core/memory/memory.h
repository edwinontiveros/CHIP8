#pragma once

#ifndef CHIP8_CORE_MEMORY_H
#define CHIP8_CORE_MEMORY_H 1

#include "memory_exceptions.h"

#include <format>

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

        inline constexpr std::size_t    ROM_SIZE  = 3584;
        inline constexpr types::Address ROM_BEGIN = 0x0200;
        inline constexpr types::Address ROM_END   = (ROM_BEGIN + ROM_SIZE) - 1;

        static_assert(ROM_SIZE == 3584, "CHIP8 spec defines max rom size as 3584 bytes");
        static_assert(ROM_BEGIN == 0x0200 && ROM_END == 0x0FFF,
                      "CHIP8 spec defines rom addressable space within 0x0200 - 0x0FFF");
    }  // namespace constants

    template<std::size_t size>
    using MemoryStorage = types::Storage<types::Byte, size>;

    enum class MemoryRegion : std::size_t
    {
        FONTSET,
        INTERPRETER_RESERVED,
        RAM
    };

    template<typename T>
    concept DataType = std::is_same_v<T, types::Word> || std::is_same_v<T, types::Byte>;

    class Memory final
    {
        static void validate_address(types::Address address, std::size_t size);


    public:
        void initialize_memory() noexcept;
        void clear() noexcept;

        template<DataType T>
        [[nodiscard]]
        T read(types::Address address) const;

        template<DataType T> void write(types::Address address, T value);

    private:
        MemoryStorage<constants::MEMORY_SIZE> m_data {};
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

