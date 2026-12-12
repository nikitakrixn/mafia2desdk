#pragma once

#include <cstdint>

// DE game::ai speech binding: the speech ticked module and its manager expose
// the SDS resource manager the speech data streams through.
namespace m2de::detail::game::bindings::game::ai
{
    struct functions
    {
        static constexpr std::uintptr_t get_speech_ticked_module = 0xECACD0; // M2DE_game_ai_GetSpeechTickedModule
    };

    struct speech_ticked_module
    {
        struct functions
        {
            static constexpr std::uintptr_t get_speech_manager = 0xECAC40; // M2DE_game_ai_C_SpeechTickedModule_GetSpeechManager
        };
    };

    struct speech_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t get_sds_resource_manager = 0x1DDD70; // M2DE_game_ai_C_SpeechManager_GetSDSResourceManager
        };
    };
}
