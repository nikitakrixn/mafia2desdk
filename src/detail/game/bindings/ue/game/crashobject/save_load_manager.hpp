#pragma once

#include <cstdint>

// DE ue::game::crashobject::C_SaveLoadManager binding.
namespace m2de::detail::game::bindings::ue::game::crashobject::save_load_manager
{
    struct functions
    {
        static constexpr std::uintptr_t add_dword = 0x2DCAA0; // M2DE_CSaveLoadManager_AddDword
        static constexpr std::uintptr_t add_float = 0x2DCB40; // M2DE_CSaveLoadManager_AddFloat
    };
}
