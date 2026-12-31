#pragma once

#ifndef CHIP8_EXCEPTION_H
#define CHIP8_EXCEPTION_H 1

#include <format>
#include <stdexcept>
#include <string>

namespace chip8::types::exceptions
{
    class Chip8RuntimeError : public std::runtime_error
    {
        using std::runtime_error::runtime_error;

    public:
        inline explicit Chip8RuntimeError(const std::string& message)
            : std::runtime_error(std::format("[CHIP8 runtime error] {}", message)),
              m_message(message) {}

        [[nodiscard]]
        const std::string& message() const noexcept {
            return m_message;
        }

    private:
        std::string m_message {};
    };

}  // namespace chip8::types::exceptions

#endif  // !CHIP8_EXCEPTION_H

