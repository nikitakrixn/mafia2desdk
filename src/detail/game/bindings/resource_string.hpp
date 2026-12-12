#pragma once

#include <cstdint>

// DE free function resolving a localized string id for the window/UI code.
namespace m2de::detail::game::bindings
{
    struct resource_string
    {
        struct functions
        {
            static constexpr std::uintptr_t get_localized = 0xC82890; // M2DE_GetResourceStringLocalized
        };
    };
}
