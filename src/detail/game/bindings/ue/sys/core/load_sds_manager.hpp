#pragma once

#include <cstdint>

// DE ue::sys::core::C_LoadSDSManager binding: registration point for the SDS
// resource managers owned by other subsystems.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct load_sds_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t register_sds_resource_manager   = 0x70EA10; // M2DE_ue_sys_core_C_LoadSDSManager_RegisterSDSResourceManager
            static constexpr std::uintptr_t unregister_sds_resource_manager = 0x731D10; // M2DE_ue_sys_core_C_LoadSDSManager_UnregisterSDSResourceManager
        };
    };
}
