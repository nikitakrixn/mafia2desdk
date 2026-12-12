#pragma once

#include <cstdint>

// DE ue::sys::core::C_Core binding: the object behind I_Core::GetInstance.
// The constructor is 0x10EE bytes and installs the primary vtable; the
// destructor pair releases everything the constructor allocated.
namespace m2de::detail::game::bindings::ue::sys::core
{
    inline constexpr std::uintptr_t vtable_rva           = 0x188DB68; // off_14188DB68 (96 slots)
    inline constexpr std::uintptr_t secondary_vtable_rva = 0x188DDC0; // off_14188DDC0

    struct c_core
    {
        struct functions
        {
            static constexpr std::uintptr_t construct           = 0x6AF290; // M2DE_ue_sys_core_C_Core_ctor
            static constexpr std::uintptr_t destructor          = 0x6BC650; // M2DE_ue_sys_core_C_Core_dtor
            static constexpr std::uintptr_t scalar_deleting_dtor = 0x6C6100; // M2DE_ue_sys_core_C_Core_D0
        };
    };
}
