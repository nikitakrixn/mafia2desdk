#pragma once

#include <cstddef>
#include <cstdint>

namespace m2de::detail::memory
{
    inline bool is_probably_valid_address(std::uintptr_t address) noexcept
    {
        return address >= 0x10000ull && address <= 0x00007FFFFFFFFFFFull;
    }

    template <typename T>
    inline T& field(void* self, std::ptrdiff_t offset) noexcept
    {
        return *reinterpret_cast<T*>(reinterpret_cast<std::byte*>(self) + offset);
    }

    template <typename T>
    inline const T& field(const void* self, std::ptrdiff_t offset) noexcept
    {
        return *reinterpret_cast<const T*>(reinterpret_cast<const std::byte*>(self) + offset);
    }
}
