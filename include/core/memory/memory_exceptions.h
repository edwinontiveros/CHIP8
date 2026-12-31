#pragma once

#ifndef CHIP8_CORE_MEMORY_EXCEPTIONS_H
#define CHIP8_CORE_MEMORY_EXCEPTIONS_H 1

#include <format>
#include <stdexcept>
#include <string>

#include "types/chip8_exception.h"

namespace chip8::core::memory::exceptions
{
    namespace exceptions = types::exceptions;

    class MemoryRuntimeError : public exceptions::Chip8RuntimeError
    {
        using exceptions::Chip8RuntimeError::Chip8RuntimeError;
    };

    class MemoryAccessError : public std::out_of_range
    {
        using std::out_of_range::out_of_range;

    public:
        inline explicit MemoryAccessError(const std::string& message)
            : std::out_of_range(std::format("[CHIP8 memory access error] {}", message)),
              m_message(message) {}

        [[nodiscard]]
        const std::string& message() const noexcept {
            return m_message;
        }

    private:
        std::string m_message {};
    };

    class InvalidAddress final : public MemoryAccessError
    {
        using MemoryAccessError::MemoryAccessError;
    };

    class ReadError final : public MemoryAccessError
    {
        using MemoryAccessError::MemoryAccessError;
    };

    class WriteError final : public MemoryAccessError
    {
        using MemoryAccessError::MemoryAccessError;
    };

}  // namespace chip8::core::memory::exceptions

#endif  // !CHIP8_CORE_MEMORY_EXCEPTIONS_H

