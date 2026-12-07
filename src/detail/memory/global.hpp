#pragma once

#include <cstdint>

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
                return *reinterpret_cast<T**>(address);
            }
            else
            {
                auto** pp = *reinterpret_cast<T***>(address);
                return pp ? *pp : nullptr;
            }
        }

    private:
        std::uintptr_t rva_ {};
    };
}
