#pragma once

#include <cstdint>

// DE ue::sys::physics::C_SysPhysics binding: the physics subsystem object.
// Create/Destroy own the SDK; the constructor/destructor pair manage the
// surrounding bookkeeping.
namespace m2de::detail::game::bindings::ue::sys::physics
{
    struct sys_physics
    {
        struct functions
        {
            // Returns the singleton; the module-level Initialize/Deinitialize
            // pair is what publishes and clears it.
            static constexpr std::uintptr_t get_instance = 0x83C170; // M2DE_ue_sys_physics_C_SysPhysics_GetInstance
            static constexpr std::uintptr_t construct    = 0x7FECB0; // M2DE_ue_sys_physics_C_SysPhysics_ctor
            static constexpr std::uintptr_t create       = 0x81FD90; // M2DE_ue_sys_physics_C_SysPhysics_Create
            static constexpr std::uintptr_t destroy      = 0x82E480; // M2DE_ue_sys_physics_C_SysPhysics_Destroy
            static constexpr std::uintptr_t destructor   = 0x805790; // M2DE_ue_sys_physics_C_SysPhysics_dtor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CD4F28; // M2DE_ue_sys_physics_C_SysPhysics_m_Instance
        };
    };
}
