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
        static constexpr std::uintptr_t run_menu_loop        = 0x1193C0; // M2DE_RunMenuLoop
        static constexpr std::uintptr_t run_single_threaded_game_loop = 0x1195B0; // M2DE_RunSingleThreadedGameLoop
        static constexpr std::uintptr_t set_render_states    = 0x14EFE0; // M2DE_C_InitDone::SetRenderStates

        // Per-row step callbacks read out of M2DE_g_InitModuleTable.
        static constexpr std::uintptr_t init_vfs            = 0xD7D60; // M2DE_C_InitDone::Init_VFS
        static constexpr std::uintptr_t done_vfs            = 0xD8F60; // M2DE_C_InitDone::Done_VFS
        static constexpr std::uintptr_t init_game_framework = 0xD9510; // M2DE_C_InitDone::Init_GameFramework
        static constexpr std::uintptr_t done_game_framework = 0xD9960; // M2DE_C_InitDone::Done_GameFramework
        static constexpr std::uintptr_t init_engine         = 0xD93E0; // M2DE_C_InitDone::Init_Engine
        static constexpr std::uintptr_t init_engine_pc      = 0x128940; // M2DE_C_InitDone::Init_Engine_PC
        static constexpr std::uintptr_t done_engine         = 0xD9470; // M2DE_C_InitDone::Done_Engine
        static constexpr std::uintptr_t init_script         = 0xD9FC0; // M2DE_C_InitDone::Init_Script
        static constexpr std::uintptr_t done_script         = 0xDA030; // M2DE_C_InitDone::Done_Script
    };

    // The three loop entry points are free functions, not C_InitDone or
    // C_Game members: RunMenuLoop takes no arguments at all and
    // RunSingleThreadedGameLoop only takes the context. They are grouped
    // here because RunApplicationLoop is what the Init/Done pair brackets.
    struct loop_signatures
    {
        // Drives the menu loop and, once a game is requested, the game loop,
        // until the application is asked to exit.
        using RunApplicationLoop = void (*)(const void* context);

        // Menu-only loop; no context argument in this build.
        using RunMenuLoop = void (*)();

        // Single-threaded game loop over an already-built context.
        using RunSingleThreadedGameLoop = void (*)(const void* context);
    };

    // Calling conventions for the entries above, read straight off the
    // decompiled bodies. All of them are free functions: Init and Done carry
    // no `this`, and InitModule/DoneModule take the table row as their only
    // argument rather than a C_InitDone instance.
    struct signatures
    {
        // Runs every registered init step. -1 runs all of them; a value >= 0
        // stops the walk at that index. Returns 1 only when the walk finished.
        using Init = std::uint8_t (*)(std::int32_t max_init_step);

        // Shutdown counterpart of Init. Static, no receiver.
        using Done = std::uint64_t (*)();

        // Constant number of rows in the table (29 for this build).
        using GetModuleCount = std::int64_t (*)();

        // Calls entry->init_callback when present, stores its result into
        // entry->initialized and returns it; otherwise returns the stored flag.
        using InitModule = std::int64_t (*)(const module_entry* entry);

        // Calls entry->done_callback when present and the row is initialized.
        // Returns 1 when there is nothing left to do or the callback succeeded.
        using DoneModule = std::uint8_t (*)(const module_entry* entry);
    };

    struct globals
    {
        static constexpr std::uintptr_t command_line = 0x1CA1F78; // M2DE_C_InitDone::m_CommandLine
        static constexpr std::uintptr_t context      = 0x1CA1F80; // M2DE_C_InitDone::s_M2Context
        static constexpr std::uintptr_t module_table = 0x1C27EB0; // M2DE_g_InitModuleTable
    };
}
