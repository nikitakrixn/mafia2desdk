#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_EffectsIdTableManager binding: loads the
// effects-id table the deformation code indexes into.
namespace m2de::detail::game::bindings::ue::game::crashobject
{
    struct effects_id_table_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t load_effects_id = 0x300EF0; // M2DE_ue_game_crashobject_C_EffectsIdTableManager_LoadEffectsId
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CAC978; // M2DE_C_EffectsIdTableManager_m_Instance
        };
    };
}
