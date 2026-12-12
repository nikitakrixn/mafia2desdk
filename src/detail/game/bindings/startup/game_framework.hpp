#pragma once

#include <cstdint>

// DE GameFramework row helpers: the descriptor read by Init_GameFramework,
// plus the framework object that Init_GameFramework builds and Done_GameFramework
// tears down.
namespace m2de::detail::game::bindings::startup::game_framework
{
    struct functions
    {
        // Fills the S_Init descriptor handed to the framework initialiser.
        static constexpr std::uintptr_t initialize = 0x3AFA60; // M2DE_Initialize_S_Init

        // Builds the framework ticked module, registers it with the ticked
        // module manager and creates the system interfaces.
        static constexpr std::uintptr_t initialize_mafia_framework   = 0x3EC010; // M2DE_InitializeMafiaFramework
        static constexpr std::uintptr_t deinitialize_mafia_framework = 0x3DF770; // M2DE_DeinitializeMafiaFramework
    };
}
