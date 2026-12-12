#pragma once

#include <cstdint>

// DE mafia_gui::C_GameInitController binding.
//
// Only the pre-init hook is mapped so far. The body is empty in this build,
// which is why it is reached through a this-adjustor thunk rather than a
// direct call.
namespace m2de::detail::game::bindings::mafia_gui::c_game_init_controller
{
    struct functions
    {
        // Empty body in this build: a no-op pre-init hook.
        static constexpr std::uintptr_t pre_init = 0xD2B760; // M2DE_mafia_gui_C_GameInitController_PreInit

        // Non-virtual this-adjustor thunk: shifts the receiver by +0x18 and
        // falls through to pre_init above.
        static constexpr std::uintptr_t pre_init_thunk = 0x13CF10; // M2DE_mafia_gui_C_GameInitController_PreInit_thunk
    };
}
