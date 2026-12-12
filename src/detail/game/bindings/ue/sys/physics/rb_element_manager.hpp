#pragma once

#include <cstdint>

// DE ue::sys::physics::C_RBElementManager binding.
namespace m2de::detail::game::bindings::ue::sys::physics
{
    struct rb_element_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t destroy_rb_material = 0x82FF00; // M2DE_ue_sys_physics_C_RBElementManager_DestroyRBMaterial
        };
    };
}
