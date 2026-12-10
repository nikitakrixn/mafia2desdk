#pragma once

#include <cstdint>

// DE WinMain entry chain (RVA 0xAB4F0).
namespace m2de::detail::game::bindings::startup::win_main
{
    struct functions
    {
        static constexpr std::uintptr_t entry              = 0xAB4F0; // WinMain
        static constexpr std::uintptr_t system_parameters  = 0xAB320; // sub_1400AB320
    };
}
