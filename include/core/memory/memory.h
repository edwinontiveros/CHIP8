#pragma once

#ifndef CHIP8_CORE_MEMORY_H
#define CHIP8_CORE_MEMORY_H 1

#include <cstddef>

#include "types/chip8_types.h"

namespace chip8::core::memory
{
    namespace types = chip8::types;

    template<std::size_t size>
    using MemoryStorage = types::Storage<types::Byte, size>;


    namespace constants
    {
        static constexpr std::size_t    MEMORY_SIZE  = 1024 * 4;
        static constexpr types::Address MEMORY_BEGIN = 0x0000;
        static constexpr types::Address MEMORY_END   = MEMORY_SIZE - 1;

        static constexpr std::size_t    FONTSET_SIZE  = 80;
        static constexpr types::Address FONTSET_BEGIN = MEMORY_BEGIN;
        static constexpr types::Address FONTSET_END   = (FONTSET_BEGIN + FONTSET_SIZE) - 1;

        static constexpr std::size_t    INTERPRETER_SIZE  = 432;
        static constexpr types::Address INTERPRETER_BEGIN = FONTSET_END + 1;
        static constexpr types::Address INTERPRETER_END =
            (INTERPRETER_BEGIN + INTERPRETER_SIZE) - 1;

        static constexpr std::size_t    ROM_SIZE  = 3584;
        static constexpr types::Address ROM_BEGIN = INTERPRETER_END + 1;
        static constexpr types::Address ROM_END   = (ROM_BEGIN + ROM_SIZE) - 1;

        static_assert(MEMORY_SIZE == 4096, "CHIP8 spec defines total memory size as 4KB.");
        static_assert(MEMORY_BEGIN == 0x0000 && MEMORY_END == 0x0FFF,
                      "CHIP8 spec defines total addressable memory within 0x0000 - 0x0FFF");

        static_assert(FONTSET_SIZE == 80, "CHIP8 spec defines fontset size to be 80 bytes");
        static_assert(FONTSET_BEGIN == 0x0000 && FONTSET_END == 0x004F,
                      "CHIP8 spec defines fontset memory within 0x0000 and 0x004F");

        static_assert(INTERPRETER_SIZE == 432,
                      "CHIP8 spec defines reserved interpreter memory to be 432 bytes");
        static_assert(INTERPRETER_BEGIN == 0x0050 && INTERPRETER_END == 0x01FF,
                      "CHIP8 spec defines reserved interpreter memory within 0x0050 - 0x01FF");

        static_assert(ROM_SIZE == 3584, "CHIP8 spec defines max rom size as 3584 bytes");
        static_assert(ROM_BEGIN == 0x0200 && ROM_END == 0x0FFF,
                      "CHIP8 spec defines rom addressable space within 0x0200 - 0x0FFF");

        static_assert(FONTSET_SIZE + INTERPRETER_SIZE + ROM_SIZE == 4096,
                      "CHIP8 total memory regions must equal to 4KB");
    }  // namespace constants
}  // namespace chip8::core::memory

#endif  // !CHIP8_CORE_MEMORY_H

