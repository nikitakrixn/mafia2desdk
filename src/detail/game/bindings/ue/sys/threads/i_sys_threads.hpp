#pragma once

#include <cstdint>

// DE ue::sys::threads::I_SysThreads binding (interface).
namespace m2de::detail::game::bindings::ue::sys::threads::i_sys_threads
{
    struct functions
    {
        static constexpr std::uintptr_t get_instance = 0xA388A0; // M2DE_ISysThreads_GetInstance
    };
}
