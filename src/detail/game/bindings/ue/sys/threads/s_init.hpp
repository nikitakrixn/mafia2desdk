#pragma once

#include <cstdint>

// DE ue::sys::threads::S_Init binding: the tiny descriptor the threads
// module is initialised from.
namespace m2de::detail::game::bindings::ue::sys::threads::s_init
{
    struct functions
    {
        // Writes 0x0A into the descriptor and returns the receiver. No other
        // field is touched, so the struct is a single word in this build.
        static constexpr std::uintptr_t constructor = 0xA33B80; // M2DE_ue_sys_threads_S_Init_ctor
    };
}
