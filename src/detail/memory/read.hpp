#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <string_view>
#include <type_traits>

#include <Windows.h>

#include "detail/memory/address.hpp"

namespace m2de::detail::memory
{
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

    // Reads a NUL-terminated string out of game memory, one guarded byte at a
    // time, so a stale pointer cannot fault the process. Yields std::nullopt
    // when the address is unusable, a byte cannot be read, or no terminator
    // shows up within `maximum_length`.
    //
    // The returned view borrows game memory: it stays valid only while the
    // game image stays mapped.
    inline std::optional<std::string_view> try_read_c_string(
        std::uintptr_t address, std::size_t maximum_length = 64) noexcept
    {
        if (!is_probably_valid_address(address))
            return std::nullopt;

        for (std::size_t length = 0; length < maximum_length; ++length)
        {
            const auto character = try_read<char>(address + length);
            if (!character)
                return std::nullopt;

            if (*character == '\0')
                return std::string_view(reinterpret_cast<const char*>(address), length);
        }

        return std::nullopt;
    }
}
