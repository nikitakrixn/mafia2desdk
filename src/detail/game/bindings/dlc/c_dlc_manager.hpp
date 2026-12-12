#pragma once

#include <cstdint>

// DE C_DLCManager binding: concrete manager behind I_DLCManager. The
// constructor installs the C_TickedModule base vtable first and then the
// derived pair, and registers itself in C_TickedModule::m_AllModules.
namespace m2de::detail::game::bindings::dlc
{
    struct c_dlc_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t construct = 0x39AC80; // M2DE_C_DLCManager_ctor
        };
    };
}
