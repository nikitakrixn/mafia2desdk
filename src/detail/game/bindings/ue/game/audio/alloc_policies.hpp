#pragma once

#include <cstdint>

// DE ue::game::audio allocation-policy singletons: one instance per policy
// type, both published before any audio object is allocated.
namespace m2de::detail::game::bindings::ue::game::audio
{
    struct sector_scene_alloc_policy
    {
        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CABBC0; // M2DE_ue_game_audio_C_SectorSceneAllocPolicy_m_Instance
        };
    };

    struct sound_table_alloc_policy
    {
        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CABBB8; // M2DE_ue_game_audio_C_SoundTableAllocPolicy_m_Instance
        };
    };
}
