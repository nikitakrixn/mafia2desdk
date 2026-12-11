#pragma once

#include <cstdint>

// DE C_Game binding.
//
// The class registers itself as a ticked module: the object header is the
// CTickedModule prefix (vtable at +0x00, next/prev links at +0x08/+0x10, laid
// out in ticked_module_manager.hpp) and the C_Game state starts at +0x08. The
// name is the one the engine's own GetClassName returns, `C_Game`.
//
// Only what the engine's own getters touch is listed. The furthest any of
// them reads is +0x19F, so nothing past that is claimed.
namespace m2de::detail::game::bindings
{
    struct c_game
    {
        struct offsets
        {
            static constexpr std::ptrdiff_t ticked_module = 0x00; // CTickedModule header
            static constexpr std::ptrdiff_t state_flags   = 0x08; // dword, see state_bits
            static constexpr std::ptrdiff_t tick_counter  = 0x0C; // uint, GetTickCounter
            static constexpr std::ptrdiff_t field_0x48    = 0x48; // byte, current game phase
            static constexpr std::ptrdiff_t actors_pack   = 0x58; // GetActorsPack returns this + 0x58
            // Four qword slots; index 0 is the active player.
            static constexpr std::ptrdiff_t entity_slots  = 0x180;
            static constexpr std::size_t entity_slot_count = 4;
        };

        // Bits of the state word at +0x08. Every one of them is read back by
        // a vtable accessor of the same name.
        struct state_bits
        {
            static constexpr std::uint32_t game_inited = 0x1;  // IsGameInited
            static constexpr std::uint32_t opened      = 0x2;  // IsOpened
            static constexpr std::uint32_t suspended   = 0x4;  // Set/IsSuspended
            static constexpr std::uint32_t flag_3      = 0x8;  // IsFlagBit3
            static constexpr std::uint32_t flag_4      = 0x10; // SetFlagBit4
        };

        struct functions
        {
            // Construction and teardown.
            static constexpr std::uintptr_t constructor      = 0x3D1650; // M2DE_C_Game_Constructor
            static constexpr std::uintptr_t destructor_impl  = 0x3D3520; // M2DE_C_Game_Destructor_Impl
            static constexpr std::uintptr_t dtor             = 0x3D5AB0; // M2DE_C_Game_Dtor

            // Ticked-module slots; the object is registered as a module, so
            // these two are shared with every other CTickedModule.
            static constexpr std::uintptr_t get_module_id      = 0x0A78D0; // M2DE_TickedModule_VT_GetModuleId7
            static constexpr std::uintptr_t get_fixed_time_step = 0x0A7D80; // M2DE_TickedModule_VT_GetFixedTimeStep_5ms

            // Life cycle.
            static constexpr std::uintptr_t open            = 0x3EFE50; // M2DE_C_Game_Open
            static constexpr std::uintptr_t close           = 0x3DB0F0; // M2DE_C_Game::Close
            static constexpr std::uintptr_t is_opened       = 0x3EC5D0; // M2DE_C_Game_IsOpened
            static constexpr std::uintptr_t game_init       = 0x3E3880; // M2DE_C_Game_GameInit
            static constexpr std::uintptr_t game_done       = 0x3E3160; // M2DE_C_Game_GameDone
            static constexpr std::uintptr_t game_restore    = 0x3E7690; // M2DE_C_Game_GameRestore
            static constexpr std::uintptr_t is_game_inited  = 0x3EC4F0; // M2DE_C_Game_IsGameInited

            // State word at +0x08.
            static constexpr std::uintptr_t set_suspended   = 0x3E2890; // M2DE_C_Game_SetSuspended
            static constexpr std::uintptr_t is_suspended    = 0x3EC4E0; // M2DE_C_Game_IsSuspended
            static constexpr std::uintptr_t is_flag_bit_3   = 0x3EC710; // M2DE_C_Game_IsFlagBit3
            static constexpr std::uintptr_t set_flag_bit_4  = 0x3E0030; // M2DE_C_Game_SetFlagBit4

            // Frame and entities.
            static constexpr std::uintptr_t tick                = 0x3F9F00; // M2DE_C_Game_Tick
            static constexpr std::uintptr_t get_tick_counter    = 0x3EB340; // M2DE_C_Game_GetTickCounter
            static constexpr std::uintptr_t get_actors_pack     = 0x3E9100; // M2DE_C_Game_GetActorsPack
            static constexpr std::uintptr_t get_entity_from_index = 0x3E90B0; // M2DE_C_Game_GetEntityFromIndex
            static constexpr std::uintptr_t set_entity_at_index = 0x3F7A20; // M2DE_C_Game_SetEntityAtIndex
            static constexpr std::uintptr_t invalidate_entity   = 0x3EC290; // M2DE_C_Game_InvalidateEntity
            static constexpr std::uintptr_t activate_entity     = 0x3D7C30; // M2DE_C_Game_ActivateEntity
            static constexpr std::uintptr_t on_entity_deleted   = 0x3EFAD0; // M2DE_C_Game_OnEntityDeleted

            // Plain accessors.
            static constexpr std::uintptr_t get_field_0x48   = 0x3ECF70; // M2DE_C_Game_GetField0x48
            static constexpr std::uintptr_t get_class_name   = 0x3EB2C0; // M2DE_C_Game_GetClassName
        };

        struct globals
        {
            // `*(base + RVA) -> C_Game*`. Single indirection.
            static constexpr std::uintptr_t instance   = 0x1CAF770; // M2DE_g_C_Game
            // The literal GetClassName returns.
            static constexpr std::uintptr_t class_name = 0x186F518; // aC_Game -> "C_Game"
        };

        static constexpr std::uintptr_t vtable = 0x186F450; // M2DE_VT_C_Game (25 slots)
    };
}
