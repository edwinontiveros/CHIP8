#pragma once

#ifndef CHIP8_CORE_MEMORY_FONTSET_H
#define CHIP8_CORE_MEMORY_FONTSET_H 1

#include <algorithm>
#include <cstdint>

#include "types/chip8_types.h"

namespace chip8::core::memory::fontset
{
    namespace types = chip8::types;

    namespace constants
    {
        inline constexpr std::size_t    BUILTIN_FONTSETS = 16;
        inline constexpr std::size_t    FONT_WIDTH       = 8;
        inline constexpr std::size_t    FONT_HEIGHT      = 5;
        inline constexpr std::size_t    FONTSET_SIZE     = BUILTIN_FONTSETS * FONT_HEIGHT;
        inline constexpr types::Address FONTSET_BEGIN    = 0x0000;
        inline constexpr types::Address FONTSET_END      = (FONTSET_BEGIN + FONTSET_SIZE) - 1;

        static_assert(FONTSET_SIZE == 80, "CHIP8 spec defines fontset size to be 80 bytes");
        static_assert(FONTSET_BEGIN == 0x0000 && FONTSET_END == 0x004F,
                      "CHIP8 spec defines fontset memory within 0x0000 and 0x004F");

    }  // namespace constants

    enum class FontIndex : std::size_t
    {
        FONT_0,
        FONT_1,
        FONT_2,
        FONT_3,
        FONT_4,
        FONT_5,
        FONT_6,
        FONT_7,
        FONT_8,
        FONT_9,
        FONT_A,
        FONT_B,
        FONT_C,
        FONT_D,
        FONT_E,
        FONT_F,
    };

    using FontHex = std::uint32_t;

    enum class CompressedFont : FontHex
    {
        FONT_0 = 0xF999F,
        FONT_1 = 0x26227,
        FONT_2 = 0xF1F8F,
        FONT_3 = 0xF1F1F,
        FONT_4 = 0x99F11,
        FONT_5 = 0xF8F1F,
        FONT_6 = 0xF8F9F,
        FONT_7 = 0xF1244,
        FONT_8 = 0xF9F9F,
        FONT_9 = 0xF9F1F,
        FONT_A = 0xF9F99,
        FONT_B = 0xE9E9E,
        FONT_C = 0xF888F,
        FONT_D = 0xE999E,
        FONT_E = 0xF8F8F,
        FONT_F = 0xF8F88
    };

    template<typename T, std::size_t size>
    using FontsetStorage = types::Storage<T, size>;

    using FontSprite = FontsetStorage<types::Byte, constants::FONT_HEIGHT>;

    class DefaultFontset final
    {
        DefaultFontset() = delete;

        [[nodiscard]]
        static constexpr auto decompress_font(FontIndex index) noexcept {
            FontSprite fs {};

            const auto font = m_fontset[static_cast<std::size_t>(index)];

            for (int shift = 16, i = 0; shift >= 0; shift -= 4, ++i) {
                const auto nibble = (font >> shift) & 0x0F;

                fs[i] = static_cast<types::Byte>(nibble << 4);
            }

            return fs;
        }

        [[nodiscard]]
        static constexpr auto font_sprite(FontIndex index) noexcept {
            return decompress_font(index);
        }

        static constexpr auto font_hex = [](CompressedFont f) noexcept {
            return static_cast<FontHex>(f);
        };

    private:
        static constexpr FontsetStorage m_fontset = {
            font_hex(CompressedFont::FONT_0), font_hex(CompressedFont::FONT_1),
            font_hex(CompressedFont::FONT_2), font_hex(CompressedFont::FONT_3),
            font_hex(CompressedFont::FONT_4), font_hex(CompressedFont::FONT_5),
            font_hex(CompressedFont::FONT_6), font_hex(CompressedFont::FONT_7),
            font_hex(CompressedFont::FONT_8), font_hex(CompressedFont::FONT_9),
            font_hex(CompressedFont::FONT_A), font_hex(CompressedFont::FONT_B),
            font_hex(CompressedFont::FONT_C), font_hex(CompressedFont::FONT_D),
            font_hex(CompressedFont::FONT_E), font_hex(CompressedFont::FONT_F)
        };

    public:
        [[nodiscard]]
        static constexpr auto decompress_fontset() noexcept {
            FontsetStorage<FontSprite, constants::BUILTIN_FONTSETS> fonts {};

            for (std::size_t i = 0; i < fonts.size(); ++i) {
                fonts[i] = font_sprite(static_cast<FontIndex>(i));
            }

            return fonts;
        }

        [[nodiscard]]
        static constexpr auto flat() noexcept {
            constexpr auto fontset = decompress_fontset();

            fontset::FontsetStorage<types::Byte, fontset::constants::FONTSET_SIZE> fs {};

            std::size_t font_offset = 0;
            for (const auto& font: fontset) {
                std::ranges::copy(font, fs.begin() + font_offset);
                font_offset += font.size();
            }

            return fs;
        }
    };

}  // namespace chip8::core::memory::fontset

#endif  // !CHIP8_CORE_MEMORY_FONTSET_H

