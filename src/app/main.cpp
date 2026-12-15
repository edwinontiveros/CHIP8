#include <format>
#include <iostream>

#include "core/memory/fontset.h"
#include "types/chip8_types.h"

int main() {
    std::cout << "Chip8 emulator" << '\n';

    namespace fontset = chip8::core::memory::fontset;
    namespace types   = chip8::types;

    const auto fonts = fontset::DefaultFontset::decompress_fontset();

    int fn = 0;
    for (const auto& font: fonts) {
        std::cout << "Decompressed fontsets:" << '\n';
        std::cout << std::format("Fontset for '{:X}' sprite", fn++) << '\n';
        for (const auto& b: font) { std::cout << std::format("{:#x} ", b); }
        std::cout << '\n' << '\n';
    }

    return 0;
}

