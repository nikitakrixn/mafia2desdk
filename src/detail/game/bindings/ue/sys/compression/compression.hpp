#pragma once

#include <cstdint>

// DE ue::sys::compression binding.
namespace m2de::detail::game::bindings::ue::sys::compression
{
    struct functions
    {
        static constexpr std::uintptr_t deinitialize = 0x65C9E0; // M2DE_ue_sys_compression_Deinitialize
    };
}
