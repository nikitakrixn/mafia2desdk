#pragma once

#include <cstdint>

// DE ue::sys::memorymanager binding. Only confirmed members are listed.
//
// Init graph (closed, no unknown callees):
//   Initialize -> { InitLock, DispatchToAllocator }
//   DispatchToAllocator -> LazyInit -> Initialize
//   LazyInit -> IncrementInitCounter
namespace m2de::detail::game::bindings::ue::sys::memorymanager
{
    struct functions
    {
        static constexpr std::uintptr_t s_init_construct   = 0x7C7420; // M2DE_ue_sys_memorymanager_S_Init::S_Init
        static constexpr std::uintptr_t initialize         = 0x7D4E00; // M2DE_ue_sys_memorymanager::Initialize
        static constexpr std::uintptr_t init_lock          = 0x7DADA0; // sub_1407DADA0
        static constexpr std::uintptr_t dispatch_allocator = 0x0B2200; // M2DE_MemoryManager_DispatchToAllocator
        static constexpr std::uintptr_t lazy_init          = 0x7C72A0; // M2DE_MemoryManager_LazyInit
        static constexpr std::uintptr_t increment_counter  = 0x15EC180; // M2DE_MemoryManager_IncrementInitCounter

        // Builds a fixed-size allocator with the engine's default settings.
        static constexpr std::uintptr_t create_fixed_allocator_dynamic_default =
            0x7CF2B0; // M2DE_ue_sys_memorymanager_CreateFixedAllocatorDynamicDefault
    };

    struct globals
    {
        static constexpr std::uintptr_t global_new_memory_buffer_size              = 0x1CBC188; // M2DE_ue::sys::memorymanager::gGlobalNewMemoryBufferSize
        static constexpr std::uintptr_t global_new_small_blocks_memory_buffer_size = 0x1CD4590; // M2DE_ue::sys::memorymanager::gGlobalNewSmallBlocksMemoryBufferSize

        // Single instance published by Initialize and cleared again by the
        // shutdown path in sub_1407D1B20. Also installed as the allocator of
        // the Lua class registry vector.
        static constexpr std::uintptr_t instance = 0x1CD4A38; // M2DE_ue_sys_memorymanager_g_instance
    };
}
