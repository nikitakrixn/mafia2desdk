#pragma once

#include <cstdint>

// DE ue::sys::core::C_MaterialManager binding.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct c_material_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t load_mtl = 0x6F8DE0; // M2DE_ue::sys::core::C_MaterialManager::LoadMTL
        };
    };
}
