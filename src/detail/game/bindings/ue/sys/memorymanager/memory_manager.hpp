#pragma once

#include <cstdint>

// DE ue::sys::memorymanager binding. Only confirmed members are listed.
namespace m2de::detail::game::bindings::ue::sys::memorymanager
{
    struct functions
    {
        static constexpr std::uintptr_t s_init_construct = 0x7C7420; // M2DE_ue_sys_memorymanager_S_Init::S_Init
        static constexpr std::uintptr_t initialize       = 0x7D4E00; // M2DE_ue_sys_memorymanager::Initialize
    };

    struct globals
    {
        static constexpr std::uintptr_t global_new_memory_buffer_size              = 0x1CBC188; // M2DE_ue::sys::memorymanager::gGlobalNewMemoryBufferSize
        static constexpr std::uintptr_t global_new_small_blocks_memory_buffer_size = 0x1CD4590; // M2DE_ue::sys::memorymanager::gGlobalNewSmallBlocksMemoryBufferSize
    };
}
