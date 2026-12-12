#pragma once

#include <cstdint>

// DE ue::gfx::effects module binding: the Effects half of the Others row of
// the init table.
namespace m2de::detail::game::bindings::ue::gfx::effects
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x51F1E0; // M2DE_ue_gfx_effects_Initialize
        static constexpr std::uintptr_t deinitialize = 0x50EA70; // M2DE_ue_gfx_effects_Deinitialize
    };

    // Init descriptor filled in before Initialize is called.
    struct s_init
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x4FC9B0; // M2DE_ue_gfx_effects_S_Init_ctor
        };
    };

    struct load_sds_effects_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x4FBE40; // M2DE_ue_gfx_effects_C_LoadSDSEffectsManager_ctor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CB2130; // M2DE_ue_gfx_effects_C_GfxEffects_LoadSDSEffectsManager
        };
    };
}
