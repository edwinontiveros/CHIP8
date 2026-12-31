#include "core/memory/memory.h"

#include <algorithm>
#include <format>
#include <utility>
#include <stdexcept>

#include "core/memory/fontset.h"
#include "core/memory/memory_exceptions.h"
#include "types/chip8_types.h"

namespace chip8::core::memory
{
    void Memory::clear() noexcept { m_data.fill(0); }

    ConstMemorySpan Memory::fontset_region() const { return Memory::region(MemoryRegion::FONTSET); }

    MemorySpan Memory::fontset_region() { return Memory::region(MemoryRegion::FONTSET); }

    ConstMemorySpan Memory::interpreter_reserved() const {
        return Memory::region(MemoryRegion::INTERPRETER_RESERVED);
    }

    MemorySpan Memory::interpreter_reserved() {
        return Memory::region(MemoryRegion::INTERPRETER_RESERVED);
    }

    ConstMemorySpan Memory::ram() const { return Memory::region(MemoryRegion::RAM); }

    MemorySpan Memory::ram() { return Memory::region(MemoryRegion::RAM); }

    ConstMemorySpan Memory::dump() const { return Memory::region(MemoryRegion::MEMORY_DUMP); }

    void Memory::initialize_memory() noexcept {
        clear();
        std::ranges::copy(fontset::DefaultFontset::flat(), m_data.begin());
    }

    void Memory::validate_address(const MemoryRange& range) {
        const auto is_invalid_address = [range]() {
            const auto        start           = static_cast<std::size_t>(range.first);
            const std::size_t alignment_bound = constants::MEMORY_SIZE - start;
            return (start > constants::MEMORY_SIZE || range.second > alignment_bound);
        }();

        if (is_invalid_address) {
            throw memory::exceptions::InvalidAddress(std::format("Address {:#04x} out of bounds",
                                                                 range.first));
        }
    }

    template<>
    types::Byte Memory::read<types::Byte>(types::Address address) const {
        Memory::validate_address({address, alignof(types::Byte)});
        try
        {
            return m_data[address];
        }
        catch (const std::out_of_range& e)
        {
            throw exceptions::ReadError(e.what());
        }
    }

    template<>
    types::Word Memory::read<types::Word>(types::Address address) const {
        Memory::validate_address({address, alignof(types::Word)});

        const auto high = static_cast<types::Word>(read<types::Byte>(address));
        const auto low  = static_cast<types::Word>(read<types::Byte>(address + 1));

        return static_cast<types::Word>((high << 8) | low);
    }

    template<>
    void Memory::write<types::Byte>(types::Address address, types::Byte value) {
        Memory::validate_address({address, alignof(types::Byte)});
        m_data[address] = value;
    }

    template<>
    void Memory::write<types::Word>(types::Address address, types::Word value) {
        Memory::validate_address({address, alignof(types::Word)});

        const auto high = static_cast<types::Byte>(value >> 8);
        const auto low  = static_cast<types::Byte>(value & 0x00FF);

        write<types::Byte>(address, high);
        write<types::Byte>(address + 1, low);
    }

    ConstMemorySpan Memory::span(const MemoryRange& range) const {
        validate_address(range);
        return ConstMemorySpan(m_data).subspan(range.first, range.second);
    }

    MemorySpan Memory::span(const MemoryRange& range) {
        validate_address(range);
        return MemorySpan(m_data).subspan(range.first, range.second);
    }

    ConstMemorySpan Memory::region(MemoryRegion region) const {
        return Memory::span(region_bounds(region));
    }

    MemorySpan Memory::region(MemoryRegion region) { return Memory::span(region_bounds(region)); }

}  // namespace chip8::core::memory
