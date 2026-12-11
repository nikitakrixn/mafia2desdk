#pragma once

#include <cstdint>

// DE ue::sys::compression binding.
namespace m2de::detail::game::bindings::ue::sys::compression
{
    struct functions
    {
        // Both are idempotent: Initialize refuses to run twice and returns
        // 0 when the singleton already exists.
        static constexpr std::uintptr_t initialize   = 0x65CE40; // M2DE_ue_sys_compression_Initialize
        static constexpr std::uintptr_t deinitialize = 0x65C9E0; // M2DE_ue_sys_compression_Deinitialize

        // Singleton created by Initialize and cleared by Deinitialize.
        static constexpr std::uintptr_t singleton    = 0x1CB2FF0; // qword_141CB2FF0
    };
}
