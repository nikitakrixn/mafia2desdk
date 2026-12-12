#pragma once

#include <cstdint>

// DE ue::game::audio module binding: I_GameAudio is the published interface.
namespace m2de::detail::game::bindings::ue::game::audio
{
    struct functions
    {
        static constexpr std::uintptr_t get_instance   = 0x282D40; // M2DE_ue_game_audio_I_GameAudio_GetInstance
        static constexpr std::uintptr_t initialize     = 0x284FB0; // M2DE_ue_game_audio_Initialize
        static constexpr std::uintptr_t deinitialize   = 0x280150; // M2DE_ue_game_audio_Deinitialize
        static constexpr std::uintptr_t is_initialized = 0x285940; // M2DE_ue_game_audio_IsInitialized
    };

    struct globals
    {
        static constexpr std::uintptr_t module_singleton_holder = 0x1CABBE0; // M2DE_ue_game_audio_g_ModuleSingletonHolder
    };
}
