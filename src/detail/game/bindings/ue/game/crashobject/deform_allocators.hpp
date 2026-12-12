#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_DeformAllocators binding: the allocator set
// built by InitDeformAllocators and torn down by Deinitialize.
namespace m2de::detail::game::bindings::ue::game::crashobject
{
    struct deform_allocators
    {
        struct functions
        {
            static constexpr std::uintptr_t construct  = 0x2D8820; // M2DE_ue_game_crashobject_C_DeformAllocators_ctor
            static constexpr std::uintptr_t destructor = 0x2D9FE0; // M2DE_ue_game_crashobject_C_DeformAllocators_dtor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CAC980; // M2DE_C_DeformAllocators_m_DAllocator
        };
    };
}
