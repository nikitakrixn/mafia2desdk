#pragma once

#include <cstdint>

#include "detail/memory/field.hpp"

namespace m2de::detail::memory
{
    enum class Indirection
    {
        Direct,
        Single,
        Double
    };

    template <typename T, Indirection Mode>
    class Global
    {
    public:
        constexpr explicit Global(std::uintptr_t rva) noexcept
            : rva_(rva)
        {
        }

        constexpr std::uintptr_t rva() const noexcept
        {
            return rva_;
        }

        T* get(std::uintptr_t module_base) const noexcept
        {
            if (module_base == 0)
                return nullptr;

            const auto address = module_base + rva_;

            if constexpr (Mode == Indirection::Direct)
            {
                return reinterpret_cast<T*>(address);
            }
            else if constexpr (Mode == Indirection::Single)
            {
                const auto slot = try_read<T*>(address);
                if (!slot || !is_usable(*slot))
                    return nullptr;

                return *slot;
            }
            else
            {
                const auto slot = try_read<T**>(address);
                if (!slot || !is_usable(*slot))
                    return nullptr;

                const auto value = try_read<T*>(reinterpret_cast<std::uintptr_t>(*slot));
                if (!value || !is_usable(*value))
                    return nullptr;

                return *value;
            }
        }

    private:
        static bool is_usable(const T* pointer) noexcept
        {
            return pointer != nullptr
                && is_probably_valid_address(reinterpret_cast<std::uintptr_t>(pointer));
        }

        std::uintptr_t rva_ {};
    };
}
