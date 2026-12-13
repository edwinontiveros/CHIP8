#pragma once

#ifndef CHIP8_TYPES_H
#define CHIP8_TYPES_H 1

#include <cstdint>
#include <array>

namespace chip8::types
{
    using Byte = std::uint8_t;
    using Word = std::uint16_t;
    using Address = std::uint16_t;

    template<typename T, std::size_t size>
    using Storage = std::array<T, size>;
} // namespace chip8::types

#endif // !CHIP8_TYPES_H

