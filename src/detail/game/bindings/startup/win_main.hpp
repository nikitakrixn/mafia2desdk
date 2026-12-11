#pragma once

#include <cstdint>

// DE WinMain entry chain (RVA 0xAB4F0).
namespace m2de::detail::game::bindings::startup::win_main
{
    struct functions
    {
        static constexpr std::uintptr_t entry              = 0xAB4F0; // WinMain
        // Saves the animation/menu-delay/foreground-lock timeouts before
        // startup and restores them on the way out (a1 != 0 -> save).
        static constexpr std::uintptr_t system_parameters  = 0xAB320; // M2DE_SystemParameters_SaveOrRestore
        // Init(-1) + RunApplicationLoop + Done around the parsed command
        // line. Has no callers in this build; WinMain inlines the same tail.
        static constexpr std::uintptr_t run_application    = 0xAB450; // M2DE_RunApplicationFromCommandLine
    };
}
