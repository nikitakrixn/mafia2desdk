#pragma once

#include <cstdint>

// DE ue::sys::threads::C_MTScheduler binding.
namespace m2de::detail::game::bindings::ue::sys::threads
{
    struct c_mtscheduler
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0xA33400; // M2DE_ue_sys_threads_C_MTScheduler_ctor
        };
    };
}
