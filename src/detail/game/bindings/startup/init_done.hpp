#pragma once

#include <cstdint>

// DE C_InitDone binding: runs the registered init/deinit steps and owns the
// application loop entry.
namespace m2de::detail::game::bindings::startup::init_done
{
    struct functions
    {
        static constexpr std::uintptr_t init                 = 0x127150; // M2DE_C_InitDone::Init
        static constexpr std::uintptr_t done                 = 0x10E450; // M2DE_C_InitDone::Done
        static constexpr std::uintptr_t run_application_loop = 0x1192B0; // M2DE_RunApplicationLoop
        static constexpr std::uintptr_t set_render_states    = 0x14EFE0; // M2DE_C_InitDone::SetRenderStates
    };

    struct globals
    {
        static constexpr std::uintptr_t command_line = 0x1CA1F78; // M2DE_C_InitDone::m_CommandLine
        static constexpr std::uintptr_t context      = 0x1CA1F80; // M2DE_C_InitDone::s_M2Context
    };
}
