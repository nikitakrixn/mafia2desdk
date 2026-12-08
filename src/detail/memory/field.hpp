#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <type_traits>

#include <Windows.h>

namespace m2de::detail::memory
{
    inline bool is_probably_valid_address(std::uintptr_t address) noexcept
    {
        return address >= 0x10000ull && address <= 0x00007FFFFFFFFFFFull;
    }

#if defined(_MSC_VER)
    // Copies a value out of game memory and turns an access violation into
    // `false`. Deliberately free of objects with destructors: `__try` cannot be
    // used in a function that requires unwinding.
    template <typename T>
    bool try_copy(const void* source, T& destination) noexcept
    {
        static_assert(std::is_trivially_copyable_v<T>);

        __try
        {
            destination = *static_cast<const T*>(source);
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            return false;
        }

        return true;
    }
#else
    inline bool is_readable_range(std::uintptr_t address, std::size_t size) noexcept
    {
        MEMORY_BASIC_INFORMATION info {};
        if (::VirtualQuery(
                reinterpret_cast<const void*>(address), &info, sizeof(info)) != sizeof(info))
        {
            return false;
        }

        if (info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0)
            return false;

        const auto region_begin = reinterpret_cast<std::uintptr_t>(info.BaseAddress);
        const auto region_end = region_begin + info.RegionSize;

        return address + size <= region_end;
    }

    template <typename T>
    bool try_copy(const void* source, T& destination) noexcept
    {
        static_assert(std::is_trivially_copyable_v<T>);

        if (!is_readable_range(reinterpret_cast<std::uintptr_t>(source), sizeof(T)))
            return false;

        std::memcpy(&destination, source, sizeof(T));
        return true;
    }
#endif

    // Reads a value from game memory. A stale, unmapped or otherwise
    // unreadable address yields `std::nullopt` instead of faulting the process.
    template <typename T>
    std::optional<T> try_read(std::uintptr_t address) noexcept
    {
        if (!is_probably_valid_address(address))
            return std::nullopt;

        T value {};
        if (!try_copy(reinterpret_cast<const void*>(address), value))
            return std::nullopt;

        return value;
    }

    template <typename T>
    std::optional<T> try_read(std::uintptr_t base, std::ptrdiff_t offset) noexcept
    {
        return try_read<T>(base + static_cast<std::uintptr_t>(offset));
    }

    template <typename T>
    std::optional<T> try_read_field(const void* self, std::ptrdiff_t offset) noexcept
    {
        return try_read<T>(reinterpret_cast<std::uintptr_t>(self), offset);
    }
}
