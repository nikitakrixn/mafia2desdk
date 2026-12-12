#pragma once

#include <cstdint>

// DE ue::sys::core::extra_data::C_FrameExtraDataProvider binding: hands the
// per-frame extra data to whoever asks for it.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct frame_extra_data_provider
    {
        struct functions
        {
            static constexpr std::uintptr_t construct  = 0x6B1600; // M2DE_ue_sys_core_extra_data_C_FrameExtraDataProvider_ctor
            static constexpr std::uintptr_t destructor = 0x6C6600; // M2DE_ue_sys_core_extra_data_C_FrameExtraDataProvider_dtor
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CBA670; // M2DE_ue_sys_core_extra_data_frameExtraDataProvider
        };
    };
}
