#pragma once

#include <cstdint>

// DE game::ai::C_CarCommand_Hunt binding.
namespace m2de::detail::game::bindings::game::ai::car_command_hunt
{
    struct functions
    {
        static constexpr std::uintptr_t construct = 0x1038B40; // M2DE_CCarCommand_Hunt_Construct
    };
}
