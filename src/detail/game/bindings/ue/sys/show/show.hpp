#pragma once

#include <cstdint>

// DE ue::sys::show module binding: windowed presentation subsystem, entered
// through the Show row of the init table.
namespace m2de::detail::game::bindings::ue::sys::show
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0xACD7D0; // M2DE_ue_sys_show_Initialize
        static constexpr std::uintptr_t deinitialize = 0xACD480; // M2DE_ue_sys_show_Deinitialize
    };

    struct globals
    {
        static constexpr std::uintptr_t module_singleton_holder = 0x30D9070; // M2DE_ue_sys_show_ModuleSingletonHolder
    };

    // The object published by Initialize.
    struct c_show
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0xACC970; // M2DE_ue_sys_show_C_Show_ctor
        };
    };
}
