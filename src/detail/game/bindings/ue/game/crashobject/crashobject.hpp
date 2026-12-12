#pragma once

#include <cstdint>

// DE ue::game::crashobject module entry points: Initialize/Deinitialize are
// the CrashObject row of the init table, InitDeformAllocators is the piece
// that owns the deformation allocator set.
namespace m2de::detail::game::bindings::ue::game::crashobject
{
    struct functions
    {
        static constexpr std::uintptr_t initialize              = 0x302350; // M2DE_ue_game_crashobject_Initialize
        static constexpr std::uintptr_t deinitialize            = 0x2EDDF0; // M2DE_ue_game_crashobject_Deinitialize
        static constexpr std::uintptr_t init_deform_allocators  = 0x2FEFD0; // M2DE_ue_game_crashobject_InitDeformAllocators

        // Create/Destroy pair called outside the table row as well.
        static constexpr std::uintptr_t create_deform_allocators = 0xE006E0; // M2DE_CreateDeformAllocators
        static constexpr std::uintptr_t destroy_deform_allocators = 0xE067F0; // M2DE_DestroyDeformAllocators
    };
}
