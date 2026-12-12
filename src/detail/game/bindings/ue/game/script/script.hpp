#pragma once

#include <cstdint>

// DE ue::game::script module binding: builds the script machines on the way
// in and tears them down on the way out.
namespace m2de::detail::game::bindings::ue::game::script
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x458ED0; // M2DE_ue_game_script_Initialize
        static constexpr std::uintptr_t deinitialize = 0x456C30; // M2DE_ue_game_script_Deinitialize
    };

    struct script_machine_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t initialize = 0x458BB0; // M2DE_ue_game_script_C_ScriptMachineManager_Initialize
        };
    };
}
