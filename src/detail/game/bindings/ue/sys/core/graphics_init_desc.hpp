#pragma once

#include <cstdint>

// DE ue::sys::core::S_GraphicsInitDesc binding: descriptor filled in before
// the graphics subsystem is brought up.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct s_graphics_init_desc
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x6B8450; // M2DE_ue_sys_core_S_GraphicsInitDesc_ctor
        };
    };
}
