#pragma once

#include <cstdint>

// DE S_WindowsStartSetup binding: persisted window/monitor setup read on
// startup and written back when it changes.
namespace m2de::detail::game::bindings
{
    struct windows_start_setup
    {
        struct functions
        {
            static constexpr std::uintptr_t load = 0xC85100; // M2DE_S_WindowsStartSetup_Load
            static constexpr std::uintptr_t save = 0xC88C00; // M2DE_S_WindowsStartSetup_Save
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x3136400; // M2DE_windowsStartSetup
        };
    };
}
