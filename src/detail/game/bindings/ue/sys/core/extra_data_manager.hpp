#pragma once

#include <cstdint>

// DE ue::sys::core::extra_data::C_ExtraDataManager binding.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct extra_data_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t construct  = 0x6B0AD0; // M2DE_ue_sys_core_extra_data_C_ExtraDataManager_ctor
            static constexpr std::uintptr_t destructor = 0x6BD360; // M2DE_ue_sys_core_extra_data_C_ExtraDataManager_dtor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CBA668; // M2DE_ue_sys_core_extra_data_extraDataManager
        };
    };
}
