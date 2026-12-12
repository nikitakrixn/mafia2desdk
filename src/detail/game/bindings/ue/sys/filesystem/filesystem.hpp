#pragma once

#include <cstdint>

// DE ue::sys::filesystem binding.
namespace m2de::detail::game::bindings::ue::sys::filesystem
{
    struct functions
    {
        // Both take the populated S_Init below; Initialize returns non-zero
        // on success and publishes the VFS object.
        static constexpr std::uintptr_t initialize   = 0xAB13B0; // M2DE_ue_sys_filesystem_Initialize
        static constexpr std::uintptr_t deinitialize = 0xAB0240; // M2DE_ue_sys_filesystem_Deinitialize
    };

    // Init descriptor filled in by C_InitDone::Init_VFS before Initialize is
    // called. The constructor defaults two of its strings to
    // "_caseSensitiveErrors" and "log.txt".
    struct s_init
    {
        struct functions
        {
            static constexpr std::uintptr_t constructor   = 0xAAE800; // M2DE_ue::sys::filesystem::S_Init::S_Init
            static constexpr std::uintptr_t destructor    = 0xAAEFE0; // M2DE_ue::sys::filesystem::S_Init::_S_Init
        };
    };
}
