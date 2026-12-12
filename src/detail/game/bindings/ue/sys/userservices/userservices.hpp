#pragma once

#include <cstdint>

// DE ue::sys::userservices module binding: PreInitialization runs from the
// UserServices row of the init table, Initialize/Deinitialize from the
// SysUserServices row.
namespace m2de::detail::game::bindings::ue::sys::userservices
{
    struct functions
    {
        static constexpr std::uintptr_t pre_initialization = 0xAAB1B0; // M2DE_ue_sys_userservices_PreInitialization
        static constexpr std::uintptr_t initialize         = 0xAA98B0; // M2DE_ue_sys_userservices_Initialize
        static constexpr std::uintptr_t deinitialize       = 0xAA74A0; // M2DE_ue_sys_userservices_Deinitialize
    };

    struct globals
    {
        static constexpr std::uintptr_t module_singleton_holder = 0x30D8E60; // M2DE_ue_sys_userservices_gModuleSingletonHolder
    };
}
