#pragma once

#include <cstdint>

// DE ue::sys::filesystem::I_VirtualFileSystem binding.
//
// The VFS is a process-wide singleton behind a getter that only reads one
// global, so the getter is safe to call at any time: it returns 0 while the
// VFS module has not been initialised yet.
namespace m2de::detail::game::bindings::ue::sys::filesystem
{
    struct virtual_file_system
    {
        struct functions
        {
            // Returns the singleton, or 0 before the VFS module has run.
            static constexpr std::uintptr_t get_instance = 0xAB0AA0; // M2DE_ue::sys::filesystem::I_VirtualFileSystem::GetInstance
        };

        struct globals
        {
            // `*(base + RVA) -> I_VirtualFileSystem*`. Single indirection.
            static constexpr std::uintptr_t instance = 0x30D8F68; // qword_1430D8F68
        };
    };
}
