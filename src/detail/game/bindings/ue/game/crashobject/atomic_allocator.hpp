#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_AtomicAllocator binding: fixed-block allocator
// used by the deformation system.
namespace m2de::detail::game::bindings::ue::game::crashobject
{
    struct atomic_allocator
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x2FC810; // M2DE_ue_game_crashobject_C_AtomicAllocator_GetInstance
        };

        struct globals
        {
            static constexpr std::uintptr_t instance  = 0x1CAC988; // M2DE_C_AtomicAllocator_m_AtomicAllocator
            static constexpr std::uintptr_t max_size  = 0x1CAC990; // M2DE_C_AtomicAllocator_m_MaxSize
            static constexpr std::uintptr_t allocator = 0x1CACA88; // M2DE_C_AtomicAllocator_m_Allocator
        };
    };
}
