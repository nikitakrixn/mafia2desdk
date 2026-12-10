#pragma once

#include <cstdint>

// DE ue::sys::utils binding.
namespace m2de::detail::game::bindings::ue::sys::utils
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0xA66D00; // M2DE_ue_sys_utils_Initialize
        static constexpr std::uintptr_t init_str     = 0xA66900; // M2DE_ue_sys_utils_InitStr
        static constexpr std::uintptr_t release_str  = 0xA72AA0; // nullsub_85 (ReleaseStr stub)
        static constexpr std::uintptr_t deinitialize = 0xA5DEA0; // M2DE_ue_sys_utils_Deinitialize
    };
}
