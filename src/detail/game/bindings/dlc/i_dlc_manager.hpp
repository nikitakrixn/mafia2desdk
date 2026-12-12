#pragma once

#include <cstdint>

// DE I_DLCManager binding: the singleton created by Init_GameFramework and
// read by C_DLCPatchProvider. It is a C_TickedModule at heart, so it carries
// two vtables.
namespace m2de::detail::game::bindings::dlc
{
    inline constexpr std::uintptr_t vtable_rva           = 0x186DED8; // M2DE_VT_C_DLCManager
    inline constexpr std::uintptr_t secondary_vtable_rva = 0x186E040; // M2DE_VT_C_DLCManager_secondary

    struct i_dlc_manager
    {
        struct functions
        {
            // Returns the singleton, allocating and constructing it on first
            // use (object size 0x188).
            static constexpr std::uintptr_t get_instance = 0x3AD9D0; // M2DE_I_DLCManager_GetInstance
        };

        struct globals
        {
            static constexpr std::uintptr_t m_instance = 0x1CAE1C0; // M2DE_I_DLCManager_m_Instance
        };
    };
}
