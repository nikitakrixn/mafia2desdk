#pragma once

#include <cstdint>

// DE ue::sys::script module binding: registers the script SDS resources while
// the subsystem is up.
namespace m2de::detail::game::bindings::ue::sys::script
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0xA23740; // M2DE_ue_sys_script_Initialize
        static constexpr std::uintptr_t deinitialize = 0xA1D790; // M2DE_ue_sys_script_Deinitialize
    };
}
