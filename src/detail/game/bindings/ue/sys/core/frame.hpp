#pragma once

#include <cstdint>

// DE ue::sys::core::C_Frame binding.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct frame
    {
        struct functions
        {
            static constexpr std::uintptr_t set_matrix = 0xC9320; // M2DE_ue_sys_core_C_Frame::SetMatrix
        };
    };
}
