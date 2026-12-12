#pragma once

#include <cstdint>

// DE ue::sys::core module-level functions and globals.
//
// The subsystem is published as a single ModuleSingletonHolder slot:
// Initialize fills it, Deinitialize clears it, I_Core::GetInstance reads it
// and IsInitialized reports whether the slot is populated.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct functions
    {
        static constexpr std::uintptr_t initialize              = 0x6F59B0; // M2DE_ue_sys_core_Initialize
        static constexpr std::uintptr_t deinitialize            = 0x6DFA80; // M2DE_ue_sys_core_Deinitialize
        static constexpr std::uintptr_t is_initialized          = 0x6F6260; // M2DE_ue_sys_core_IsInitialized
        static constexpr std::uintptr_t get_instance            = 0x6EC830; // M2DE_ue_sys_core_I_Core_GetInstance
        static constexpr std::uintptr_t test_major_version_number = 0x72C2A0; // M2DE_ue_sys_core_TestMajorVersionNumber
    };

    // Calling conventions read off the decompiled bodies: both entries are
    // free functions with no receiver.
    struct signatures
    {
        // True once the ModuleSingletonHolder slot has been filled.
        using IsInitialized = bool (*)();

        // The C_Core singleton behind I_Core, or nullptr before Initialize.
        using GetInstance = void* (*)();
    };

    struct globals
    {
        // Slot read by I_Core::GetInstance / IsInitialized.
        static constexpr std::uintptr_t module_singleton_holder = 0x1CBA6E8; // M2DE_ue_sys_core_ModuleSingletonHolder
        // Singleton instance of C_SingleMesh2DataProcessor.
        static constexpr std::uintptr_t single_mesh2_data_processor = 0x1CBA648; // M2DE_ue_sys_core_C_SingleMesh2DataProcessor_m_Instance
    };
}
