#include <format>
#include <iostream>

#include "core/memory/fontset.h"
#include "core/memory/memory.h"
#include "core/memory/memory_exceptions.h"
#include "types/chip8_types.h"

int main() {
    std::cout << "Chip8 emulator" << '\n';

    namespace types   = chip8::types;
    namespace memory  = chip8::core::memory;
    namespace fontset = memory::fontset;

    const auto fonts = fontset::DefaultFontset::decompress_fontset();

    int font_id = 0;
    for (const auto& font: fonts) {
        std::cout << "Decompressed fontsets:" << '\n';
        std::cout << std::format("Fontset for '{:X}' sprite", font_id++) << '\n';
        for (const auto& b: font) { std::cout << std::format("{:#x} ", b); }
        std::cout << '\n' << '\n';
    }

    memory::Memory mem {};
    mem.initialize_memory();

    try {
        const auto read_byte = mem.read<types::Byte>(0x1000);
        std::cout << std::hex << static_cast<int>(read_byte) << '\n';
        return 0;
    }
    catch (const memory::exceptions::MemoryOutOfBounds& e) {
        std::cerr << e.what() << '\n';
        return 0;
    }
}

