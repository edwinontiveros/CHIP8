#pragma once

#ifndef CHIP8_EXCEPTION_H
#define CHIP8_EXCEPTION_H 1

#include <stdexcept>

namespace chip8::types::exceptions
{
    class Chip8Exception : public std::runtime_error
    {
        using std::runtime_error::runtime_error;
    };
}  // namespace chip8::types::exceptions

#endif  // !CHIP8_EXCEPTION_H

