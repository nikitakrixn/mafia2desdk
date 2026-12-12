#pragma once

#include <cstdint>

// DE ue::game::audio::C_ContextMapping binding.
namespace m2de::detail::game::bindings::ue::game::audio
{
    struct context_mapping
    {
        struct functions
        {
            static constexpr std::uintptr_t get_context = 0x2827D0; // M2DE_ue_game_audio_C_ContextMapping_GetContext
        };
    };
}
