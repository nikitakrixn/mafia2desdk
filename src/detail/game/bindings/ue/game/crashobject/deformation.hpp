#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_Deformation binding.
namespace m2de::detail::game::bindings::ue::game::crashobject::deformation
{
    struct functions
    {
        static constexpr std::uintptr_t construct        = 0x2D8C90; // M2DE_CDeformation_Construct
        static constexpr std::uintptr_t can_unlink       = 0x2E29E0; // M2DE_CDeformation_CanUnlink
        static constexpr std::uintptr_t process_joint    = 0x30CD60; // M2DE_CDeformation_ProcessJoint
        static constexpr std::uintptr_t create_new_owner = 0x2EBE70; // M2DE_CDeformation_CreateNewOwner
    };
}
