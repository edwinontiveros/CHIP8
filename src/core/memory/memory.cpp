#include "core/memory/memory.h"

#include <algorithm>
#include <format>

#include "core/memory/fontset.h"
#include "core/memory/memory_exceptions.h"
#include "types/chip8_types.h"

namespace chip8::core::memory
{
    void Memory::clear() noexcept { m_data.fill(0); }

    void Memory::initialize_memory() noexcept {
        clear();
        std::ranges::copy(fontset::DefaultFontset::flat(), m_data.begin());
    }

    void Memory::validate_address(types::Address address, std::size_t size) {
        const auto start     = static_cast<std::size_t>(address);
        const auto alignment = constants::MEMORY_SIZE - start;

        if (start >= constants::MEMORY_SIZE || size > alignment) {
            throw exceptions::MemoryOutOfBounds(std::format("Address read {:#04x} out of bounds",
                                                      address));
        }
    }

    template<>
    [[nodiscard]]
    types::Byte Memory::read<types::Byte>(types::Address address) const {
        Memory::validate_address(address, alignof(types::Byte));
        return m_data[address];
    }

    template<>
    [[nodiscard]]
    types::Word Memory::read<types::Word>(types::Address address) const {
        Memory::validate_address(address, alignof(types::Word));

        const auto high = static_cast<types::Word>(read<types::Byte>(address));
        const auto low  = static_cast<types::Word>(read<types::Byte>(address + 1));

        return static_cast<types::Word>((high << 8) | low);
    }

    template<>
    void Memory::write<types::Byte>(types::Address address, types::Byte value) {
        Memory::validate_address(address, alignof(types::Byte));
        m_data[address] = value;
    }

    template<>
    void Memory::write<types::Word>(types::Address address, types::Word value) {
        Memory::validate_address(address, alignof(types::Word));

        const auto high = static_cast<types::Byte>(value >> 8);
        const auto low  = static_cast<types::Byte>(value & 0x00FF);

        write<types::Byte>(address, high);
        write<types::Byte>(address + 1, low);
    }

    template [[nodiscard]]
    types::Byte Memory::read<types::Byte>(types::Address) const;
    template [[nodiscard]]
    types::Word   Memory::read<types::Word>(types::Address) const;
    template void Memory::write<types::Byte>(types::Address, types::Byte);
    template void Memory::write<types::Word>(types::Address, types::Word);

}  // namespace chip8::core::memory
