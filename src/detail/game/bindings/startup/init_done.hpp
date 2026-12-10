#pragma once

#include <cstddef>
#include <cstdint>

// DE C_InitDone binding: runs the registered init/deinit steps and owns the
// application loop entry.
namespace m2de::detail::game::bindings::startup::init_done
{
    // The init/deinit table has 29 entries of 0x28 bytes.
    struct module_entry
    {
        static constexpr std::size_t size = 0x28;

        struct offsets
        {
            static constexpr std::ptrdiff_t name              = 0x00; // const char*
            static constexpr std::ptrdiff_t init_callback     = 0x08;
            static constexpr std::ptrdiff_t done_callback     = 0x10;
            static constexpr std::ptrdiff_t shutdown_callback = 0x18;
            static constexpr std::ptrdiff_t initialized       = 0x20; // byte
        };
    };

    inline constexpr std::uint32_t module_count = 29;

    struct functions
    {
        static constexpr std::uintptr_t init                 = 0x127150; // M2DE_C_InitDone::Init
        static constexpr std::uintptr_t done                 = 0x10E450; // M2DE_C_InitDone::Done
        static constexpr std::uintptr_t shutdown             = 0x154AB0; // M2DE_C_InitDone::Shutdown
        static constexpr std::uintptr_t get_module_count     = 0x11FB20; // M2DE_C_InitDone::GetModuleCount
        static constexpr std::uintptr_t init_module          = 0x1283C0; // M2DE_C_InitDone::InitModule
        static constexpr std::uintptr_t done_module          = 0x10E620; // M2DE_C_InitDone::DoneModule
        static constexpr std::uintptr_t shutdown_module      = 0x154B30; // M2DE_C_InitDone::ShutdownModule
        static constexpr std::uintptr_t run_application_loop = 0x1192B0; // M2DE_RunApplicationLoop
        static constexpr std::uintptr_t set_render_states    = 0x14EFE0; // M2DE_C_InitDone::SetRenderStates
    };

    struct globals
    {
        static constexpr std::uintptr_t command_line = 0x1CA1F78; // M2DE_C_InitDone::m_CommandLine
        static constexpr std::uintptr_t context      = 0x1CA1F80; // M2DE_C_InitDone::s_M2Context
        static constexpr std::uintptr_t module_table = 0x1C27EB0; // M2DE_g_InitModuleTable
    };
}
