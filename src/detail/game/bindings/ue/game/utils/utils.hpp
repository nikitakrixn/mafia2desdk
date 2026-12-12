#pragma once

#include <cstdint>

// DE ue::game::utils module binding: the Others row of the init table.
namespace m2de::detail::game::bindings::ue::game::utils
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x465930; // M2DE_ue_game_utils_Initialize
        static constexpr std::uintptr_t deinitialize = 0x4652F0; // M2DE_ue_game_utils_Deinitialize
    };
}
