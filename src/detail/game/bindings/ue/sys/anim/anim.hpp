#pragma once

#include <cstdint>

// DE ue::sys::anim module binding.
namespace m2de::detail::game::bindings::ue::sys::anim
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x61A5B0; // M2DE_ue_sys_anim_Initialize
        static constexpr std::uintptr_t deinitialize = 0x617DC0; // M2DE_ue_sys_anim_Deinitialize
    };
}
