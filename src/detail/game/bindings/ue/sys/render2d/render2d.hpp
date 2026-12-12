#pragma once

#include <cstdint>

// DE ue::sys::render2d module binding.
namespace m2de::detail::game::bindings::ue::sys::render2d
{
    struct functions
    {
        static constexpr std::uintptr_t initialize = 0x5F2440; // M2DE_ue_sys_render2d_Initialize
    };

    struct c_2d_object
    {
        struct functions
        {
            static constexpr std::uintptr_t set_size = 0x6016E0; // M2DE_ue_sys_render2d_C_2dObject_SetSize
        };
    };
}
