#pragma once

#include <cstdint>

// DE ue::sys::threads::S_ThreadsConfig binding.
namespace m2de::detail::game::bindings::ue::sys::threads::s_threads_config
{
    struct functions
    {
        static constexpr std::uintptr_t add_thread_prop = 0xA35790; // M2DE_S_ThreadsConfig_AddThreadProp
    };
}
