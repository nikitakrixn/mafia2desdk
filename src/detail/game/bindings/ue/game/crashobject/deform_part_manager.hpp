#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_DeformPartManager binding.
namespace m2de::detail::game::bindings::ue::game::crashobject
{
    struct deform_part_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x2FC930; // M2DE_ue_game_crashobject_C_DeformPartManager_GetInstance
            static constexpr std::uintptr_t destructor   = 0x30D710; // M2DE_ue_game_crashobject_C_DeformPartManager_dtor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CAC970; // M2DE_C_DeformPartManager_m_DeformPartManager
        };
    };
}
