#pragma once

#include <cstdint>

// DE ue::sys::physics::C_RigidBody binding.
namespace m2de::detail::game::bindings::ue::sys::physics::rigid_body
{
    struct functions
    {
        static constexpr std::uintptr_t destructor = 0x803C80; // M2DE_CRigidBody_Destructor
    };
}
