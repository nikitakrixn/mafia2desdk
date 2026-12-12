#pragma once

#include <cstdint>

// DE ue::sys::core::C_XMLManager binding: listener registry used while SDS
// resources are streamed in and out.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct xml_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t register_listener   = 0x70E280; // M2DE_ue_sys_core_C_XMLManager_RegisterListener
            static constexpr std::uintptr_t unregister_listener = 0x7319E0; // M2DE_ue_sys_core_C_XMLManager_UnregisterListener
        };
    };
}
