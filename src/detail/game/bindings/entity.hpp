#pragma once

#include <cstddef>
#include <cstdint>

// DE C_Entity binding (sizeof == 0x78, primary vtable RVA 0x186CAC8).
namespace m2de::detail::game::bindings::entity
{
    inline constexpr std::size_t class_size = 0x78;
    inline constexpr std::uintptr_t vtable_rva = 0x186CAC8; // M2DE_VT_CEntity (32 slots)

    struct offsets
    {
        static constexpr std::ptrdiff_t vtable               = 0x00;
        static constexpr std::ptrdiff_t listeners_begin      = 0x08;
        static constexpr std::ptrdiff_t listeners_end        = 0x10;
        static constexpr std::ptrdiff_t listeners_capacity   = 0x18;
        static constexpr std::ptrdiff_t processing_listeners = 0x20;
        static constexpr std::ptrdiff_t table_id             = 0x24;
        static constexpr std::ptrdiff_t flags                = 0x28;
        static constexpr std::ptrdiff_t name_hash            = 0x30;
        static constexpr std::ptrdiff_t init_props           = 0x38;
        static constexpr std::ptrdiff_t events_begin         = 0x60;
        static constexpr std::ptrdiff_t events_end           = 0x68;
        static constexpr std::ptrdiff_t events_capacity      = 0x70;
    };

    // Primary vtable slots (0..31). Derived classes inherit this struct.
    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor           = 0;
        static constexpr std::size_t get_entity_type         = 1;
        static constexpr std::size_t get_frame_node          = 2;
        static constexpr std::size_t init                    = 3;
        static constexpr std::size_t game_init               = 4;
        static constexpr std::size_t game_done               = 5;
        static constexpr std::size_t game_restore            = 6;
        static constexpr std::size_t on_activate             = 7;
        static constexpr std::size_t on_deactivate           = 8;
        static constexpr std::size_t is_active               = 9;
        static constexpr std::size_t game_save_prerequisite  = 11;
        static constexpr std::size_t game_save               = 12;
        static constexpr std::size_t game_save_dependencies  = 13;
        static constexpr std::size_t game_load_prerequisite  = 14;
        static constexpr std::size_t game_load               = 15;
        static constexpr std::size_t game_load_dependencies  = 16;
        static constexpr std::size_t entity_invalidate       = 17;
        static constexpr std::size_t add_on_event            = 18;
        static constexpr std::size_t is_safe_spawn           = 19;
        static constexpr std::size_t get_line_intersection   = 20;
        static constexpr std::size_t hide_area_action        = 21;
        static constexpr std::size_t recv_message            = 22;
        static constexpr std::size_t invalidate_relation     = 23;
        static constexpr std::size_t get_cs_interface        = 24;
        static constexpr std::size_t get_create_cs_interface = 25;
        static constexpr std::size_t set_script_sds_slot_id  = 27;
        static constexpr std::size_t set_script_machine      = 28;
        static constexpr std::size_t update_idle_fx          = 29;
        static constexpr std::size_t update_idle_rc          = 30;
        static constexpr std::size_t update                  = 31;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct               = 0x39B710; // M2DE_CEntity_Construct
        static constexpr std::uintptr_t scalar_deleting_dtor    = 0x39F310; // M2DE_CEntity_ScalarDeletingDestructor
        static constexpr std::uintptr_t get_entity_type         = 0x0B4290; // M2DE_CEntity_GetEntityType
        static constexpr std::uintptr_t get_frame_node          = 0x0B42C0; // M2DE_CEntity_GetFrameNode
        static constexpr std::uintptr_t init                    = 0x3AF940; // M2DE_CEntity_Init
        static constexpr std::uintptr_t game_init               = 0x3A8B90; // M2DE_CEntity_GameInit
        static constexpr std::uintptr_t game_done               = 0x3A7530; // M2DE_CEntity_GameDone
        static constexpr std::uintptr_t game_restore            = 0x3AA870; // M2DE_CEntity_GameRestore
        static constexpr std::uintptr_t on_activate             = 0x3B2450; // M2DE_CEntity_OnActivate
        static constexpr std::uintptr_t on_deactivate           = 0x3B26B0; // M2DE_CEntity_OnDeactivate
        static constexpr std::uintptr_t is_active               = 0x3B0430; // M2DE_CEntity_IsActive
        static constexpr std::uintptr_t game_save_prerequisite  = 0x3AB450; // M2DE_CEntity_GameSavePrerequisite
        static constexpr std::uintptr_t game_save               = 0x3AAD90; // M2DE_CEntity_GameSave
        static constexpr std::uintptr_t game_save_dependencies  = 0x3AB0A0; // M2DE_CEntity_GameSaveDependencies
        static constexpr std::uintptr_t game_load_prerequisite  = 0x3AA460; // M2DE_CEntity_GameLoadPrerequisite
        static constexpr std::uintptr_t game_load               = 0x3A9890; // M2DE_CEntity_GameLoad
        static constexpr std::uintptr_t game_load_dependencies  = 0x3A9D00; // M2DE_CEntity_GameLoadDependencies
        static constexpr std::uintptr_t entity_invalidate       = 0x3A6690; // M2DE_CEntity_EntityInvalidate
        static constexpr std::uintptr_t add_on_event            = 0x3A0B30; // M2DE_CEntity_AddOnEvent
        static constexpr std::uintptr_t is_safe_spawn           = 0x0B42E0; // M2DE_CEntity_IsSafeSpawn
        static constexpr std::uintptr_t get_line_intersection   = 0x3ADC00; // M2DE_CEntity_GetLineIntersection
        static constexpr std::uintptr_t hide_area_action        = 0x3AF750; // M2DE_CEntity_HideAreaAction
        static constexpr std::uintptr_t recv_message            = 0x3B6440; // M2DE_CEntity_RecvMessage
        static constexpr std::uintptr_t invalidate_relation     = 0x3B0400; // M2DE_CEntity_InvalidateRelation
        static constexpr std::uintptr_t get_cs_interface        = 0x0B42B0; // M2DE_CEntity_GetCsInterface
        static constexpr std::uintptr_t get_create_cs_interface = 0x0B42A0; // M2DE_CEntity_GetCreateCsInterface
        static constexpr std::uintptr_t set_script_sds_slot_id  = 0x0C99E0; // M2DE_CEntity_SetScriptSDSSlotId
        static constexpr std::uintptr_t set_script_machine      = 0x0C99D0; // M2DE_CEntity_SetScriptMachine
        static constexpr std::uintptr_t update_idle_fx          = 0x0B4450; // M2DE_CEntity_UpdateIdleFX
        static constexpr std::uintptr_t update_idle_rc          = 0x0B4460; // M2DE_CEntity_UpdateIdleRC
        static constexpr std::uintptr_t update                  = 0x3BCE00; // M2DE_CEntity_Update
        static constexpr std::uintptr_t send_message_a          = 0x3B8E60; // M2DE_CEntity_SendMessageA
        static constexpr std::uintptr_t forward_message_to_registered = 0x3A6DB0; // M2DE_CEntity_ForwardMessageToRegistered
    };

    // Sentinel table_id values observed in the entity list. A live entity
    // has neither the invalid (0) nor the destroyed (0xFFFFFFFF) value.
    struct table_id_sentinels
    {
        static constexpr std::uint32_t invalid   = 0;
        static constexpr std::uint32_t destroyed = 0xFFFFFFFFu;

        static bool is_live(std::uint32_t table_id) noexcept
        {
            return table_id != invalid && table_id != destroyed;
        }
    };
}
