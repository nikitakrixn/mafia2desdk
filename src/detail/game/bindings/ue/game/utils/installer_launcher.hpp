#pragma once

#include <cstdint>

// DE ue::game::utils::C_InstallerLauncher binding: locates and runs the
// redistributable installer next to the game executable.
namespace m2de::detail::game::bindings::ue::game::utils
{
    struct installer_launcher
    {
        struct functions
        {
            static constexpr std::uintptr_t launch_physx_installer = 0x465A00; // M2DE_ue_game_utils_C_InstallerLauncher_LaunchPhysXInstaller
        };
    };
}
