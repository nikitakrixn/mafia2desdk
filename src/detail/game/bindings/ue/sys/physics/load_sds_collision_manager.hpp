#pragma once

#include <cstdint>

// DE ue::sys::physics::C_LoadSDSCollisionManager binding.
namespace m2de::detail::game::bindings::ue::sys::physics
{
    struct load_sds_collision_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x7F77B0; // M2DE_ue_sys_physics_C_LoadSDSCollisionManager_ctor
        };
    };
}
