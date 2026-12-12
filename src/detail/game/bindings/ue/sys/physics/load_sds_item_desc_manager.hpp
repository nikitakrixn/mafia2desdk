#pragma once

#include <cstdint>

// DE ue::sys::physics::C_LoadSDSItemDescManager binding.
namespace m2de::detail::game::bindings::ue::sys::physics
{
    struct load_sds_item_desc_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x7F7800; // M2DE_ue_sys_physics_C_LoadSDSItemDescManager_ctor
        };
    };
}
