#pragma once

#include <cstdint>

namespace m2de
{
    class ObjectRef
    {
    public:
        constexpr ObjectRef() noexcept = default;

        constexpr explicit ObjectRef(std::uintptr_t address) noexcept
            : address_(address)
        {
        }

        constexpr std::uintptr_t address() const noexcept
        {
            return address_;
        }

        constexpr bool valid() const noexcept
        {
            return address_ != 0;
        }

        constexpr explicit operator bool() const noexcept
        {
            return valid();
        }

        // Primary vtable pointer stored at offset 0, or 0 if unreadable.
        std::uintptr_t vtable() const noexcept;

        // Primary vtable RVA relative to the attached game module, or 0 if
        // unreadable or outside the main module image.
        std::uintptr_t vtable_rva() const noexcept;

    protected:
        std::uintptr_t address_ {};
    };
}
