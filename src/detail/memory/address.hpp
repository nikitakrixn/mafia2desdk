#pragma once

#include <cstddef>
#include <cstdint>

namespace m2de::detail::memory
{
    // User-mode canonical address range: rejects null/low pages and kernel
    // space without touching the target process.
    inline constexpr std::uintptr_t minimum_user_address = 0x10000;
    inline constexpr std::uintptr_t maximum_user_address = 0x00007FFFFFFFFFFF;

    inline bool is_probably_valid_address(std::uintptr_t address) noexcept
    {
        return address >= minimum_user_address && address <= maximum_user_address;
    }

    // True when `address` lies in the half-open range [base, base + size).
    inline bool is_within(
        std::uintptr_t address, std::uintptr_t base, std::size_t size) noexcept
    {
        return address >= base && (address - base) < size;
    }
}
