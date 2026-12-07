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

    protected:
        std::uintptr_t address_ {};
    };
}
