#pragma once

#include <cstdint>

// DE ue::sys::physics module-level functions.
//
// Init_Physics builds a stack S_Init, runs Initialize and then reads the
// processor count; Done_Physics runs Deinitialize.
namespace m2de::detail::game::bindings::ue::sys::physics
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x83F200; // M2DE_ue_sys_physics_Initialize
        static constexpr std::uintptr_t deinitialize = 0x82D860; // M2DE_ue_sys_physics_Deinitialize
    };

    // Init descriptor filled in by C_InitDone::Init_Physics before
    // Initialize is called.
    struct s_init
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x7FF770; // M2DE_ue_sys_physics_S_Init_ctor
        };
    };
}
