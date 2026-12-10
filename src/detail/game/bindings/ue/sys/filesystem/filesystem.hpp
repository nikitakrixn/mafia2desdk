#pragma once

#include <cstdint>

// DE ue::sys::filesystem binding.
namespace m2de::detail::game::bindings::ue::sys::filesystem
{
    struct functions
    {
        static constexpr std::uintptr_t deinitialize = 0xAB0240; // M2DE_ue_sys_filesystem_Deinitialize
    };
}
