#pragma once

#include <cstdint>

// DE ue::sys::audio module binding.
namespace m2de::detail::game::bindings::ue::sys::audio
{
    struct functions
    {
        static constexpr std::uintptr_t is_initialized = 0x637130; // M2DE_ue_sys_audio_IsInitialized
    };
}
