#pragma once

#include <cstdint>

// DE ue::sys::core::C_Camera binding: projection bookkeeping only.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct camera
    {
        struct functions
        {
            static constexpr std::uintptr_t set_aspect_ratio              = 0x71C2C0; // M2DE_ue_sys_core_C_Camera_SetAspectRatio
            static constexpr std::uintptr_t recalculate_projection_matrix = 0x733900; // M2DE_ue_sys_core_C_Camera_RecalculateProjectionMatrix
        };
    };
}
