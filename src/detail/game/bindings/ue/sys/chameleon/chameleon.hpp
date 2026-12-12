#pragma once

#include <cstdint>

// DE ue::sys::chameleon module binding.
namespace m2de::detail::game::bindings::ue::sys::chameleon
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0xAD0D70; // M2DE_ue_sys_chameleon_Initialize
        static constexpr std::uintptr_t deinitialize = 0xAD0B30; // M2DE_ue_sys_chameleon_Deinitialize
    };
}
