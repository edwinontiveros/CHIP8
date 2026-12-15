#pragma once

#ifndef CHIP8_CORE_MEMORY_EXCEPTIONS_H
#define CHIP8_CORE_MEMORY_EXCEPTIONS_H 1

#include <format>
#include <string>

#include "types/chip8_exception.h"

namespace chip8::core::memory::exceptions
{
    namespace exceptions = chip8::types::exceptions;

    class MemoryError : public exceptions::Chip8Exception
    {
    public:
        explicit MemoryError(std::string message)
            : exceptions::Chip8Exception(std::format("CHIP-8 memory error: {}", message)),
              m_message(message) {}

        [[nodiscard]]
        auto& message() const noexcept {
            return m_message;
        }

    private:
        std::string m_message;
    };

    class MemoryOutOfBounds : public std::out_of_range
    {
        using std::out_of_range::out_of_range;
    };
}  // namespace chip8::core::memory::exceptions

#endif  // !CHIP8_CORE_MEMORY_EXCEPTIONS_H

