#pragma once

#include <cstdint>

// DE ue::sys::threads::C_Thread binding.
namespace m2de::detail::game::bindings::ue::sys::threads::c_thread
{
    struct functions
    {
        static constexpr std::uintptr_t destroy = 0xA37E50; // M2DE_CThread_Destroy
    };
}
