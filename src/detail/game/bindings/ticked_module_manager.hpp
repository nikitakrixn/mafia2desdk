#pragma once

#include <cstddef>
#include <cstdint>

// DE C_TickedModuleManager binding.
//
// The manager owns two parallel registries: named events (AddEvent /
// CallEvent*) and priority-sorted actions (AddAction / DelAction /
// EnableAction). Modules themselves live in a separate fixed array that any
// ticked module registers itself into.
//
// The SDK reads the registries; it never registers or dispatches.
namespace m2de::detail::game::bindings
{
    struct ticked_module_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t destructor        = 0x39FC70; // M2DE_C_TickedModuleManager_Destructor
            static constexpr std::uintptr_t add_event         = 0x3A08F0; // M2DE_C_TickedModuleManager_AddEvent
            static constexpr std::uintptr_t call_event_by_index = 0x3A16A0; // M2DE_C_TickedModuleManager_CallEventByIndex
            static constexpr std::uintptr_t call_event        = 0x3A15E0; // M2DE_C_TickedModuleManager_CallEvent
            static constexpr std::uintptr_t call_events       = 0x3A1A00; // M2DE_C_TickedModuleManager_CallEvents
            static constexpr std::uintptr_t get_event_id_from_name = 0x3AD080; // M2DE_C_TickedModuleManager_GetEventIdFromName
            static constexpr std::uintptr_t add_action        = 0x3A06D0; // M2DE_C_TickedModuleManager_AddAction
            static constexpr std::uintptr_t del_action        = 0x3A55A0; // M2DE_C_TickedModuleManager_DelAction
            static constexpr std::uintptr_t del_module_actions = 0x3A57E0; // M2DE_C_TickedModuleManager_DelModuleActions
            static constexpr std::uintptr_t enable_action     = 0x3A64F0; // M2DE_C_TickedModuleManager_EnableAction
            static constexpr std::uintptr_t process_lock_actions = 0x3B4AD0; // M2DE_C_TickedModuleManager_ProcessLockActions
            static constexpr std::uintptr_t deferred_register = 0x3A0A90; // M2DE_C_TickedModuleManager_DeferredRegister
        };

        struct globals
        {
            // `*(base + RVA) -> C_TickedModuleManager*`. Single indirection.
            static constexpr std::uintptr_t instance          = 0x1CAF038; // M2DE_g_pTickedModuleManager
            static constexpr std::uintptr_t instance_alt      = 0x1CADDB8; // g_M2DE_pTickedModuleManager

            // Fixed array of registered modules plus its live count.
            static constexpr std::uintptr_t all_modules       = 0x1CADDC0; // M2DE_CTickedModule_AllModules (128 entries)
            static constexpr std::uintptr_t all_modules_count = 0x1CADDAC; // M2DE_CTickedModule_CountAllModules (dword)
        };
    };

    // The object header every registered ticked module starts with. C_Game
    // is one of them; the links are only valid while the module is
    // registered.
    struct cticked_module
    {
        static constexpr std::size_t size = 0x18;

        struct offsets
        {
            static constexpr std::ptrdiff_t vtable = 0x00;
            static constexpr std::ptrdiff_t next   = 0x08;
            static constexpr std::ptrdiff_t prev   = 0x10;
        };
    };

    // Vtables. C_Game's vtable starts with the same five ticked-module slots
    // CTickedModule's vtable has, then continues with the C_Game methods.
    inline constexpr std::uintptr_t vt_cticked_module        = 0x186D1E0; // M2DE_VT_CTickedModule
    inline constexpr std::uintptr_t vt_ticked_module_manager = 0x186D208; // M2DE_VT_C_TickedModuleManager

    // Values the CTickedModule slots return.
    inline constexpr std::uint32_t cticked_module_id          = 7;
    inline constexpr std::uint32_t cticked_module_time_step   = 5; // milliseconds

    // The registry is a fixed array; the engine refuses entries past this.
    inline constexpr std::size_t ticked_module_capacity = 128;
}
