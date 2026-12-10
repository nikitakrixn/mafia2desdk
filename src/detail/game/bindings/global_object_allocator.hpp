#pragma once

#include <cstdint>

// DE C_GlobalObjectAllocator binding (global engine class).
namespace m2de::detail::game::bindings::global_object_allocator
{
    struct functions
    {
        static constexpr std::uintptr_t create_all  = 0x3DCD90; // M2DE_C_GlobalObjectAllocator::CreateAll
        static constexpr std::uintptr_t destroy_all = 0x3E00E0; // M2DE_C_GlobalObjectAllocator::DestroyAll
    };
}
