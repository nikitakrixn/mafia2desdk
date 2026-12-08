#pragma once

#include <cstddef>
#include <cstdint>

// Confirmed primary vtable RVAs and slot indices in Mafia II: Definitive Edition
// (image base 0x140000000, SizeOfImage 0x3898000).
namespace m2de::detail::game::vtables
{
    // Primary class vtable RVAs.
    inline constexpr std::uintptr_t entity          = 0x186CAC8; // M2DE_VT_CEntity (32 slots)
    inline constexpr std::uintptr_t actor           = 0x186D050; // M2DE_VT_CActor (50 slots)
    inline constexpr std::uintptr_t actor_vehicle   = 0x18CFE50; // M2DE_VT_CActorVehicle (72 slots)
    inline constexpr std::uintptr_t car             = 0x1850030; // M2DE_VT_CCar
    inline constexpr std::uintptr_t human2          = 0x18E5188; // M2DE_VT_CHuman2
    inline constexpr std::uintptr_t player2         = 0x184C060; // M2DE_VT_CPlayer
    inline constexpr std::uintptr_t base_seat       = 0x18CFE38; // M2DE_VT_S_BaseSeat (3 slots)
    inline constexpr std::uintptr_t car_seat        = 0x18E8458; // M2DE_VT_S_CarSeat (3 slots)
    inline constexpr std::uintptr_t entity_database = 0x186F360; // M2DE_VT_WorldEntityManager

    // C_Entity primary vtable slots (0..31).
    namespace entity_slot
    {
        inline constexpr std::size_t deleting_dtor          = 0;
        inline constexpr std::size_t get_entity_type        = 1;
        inline constexpr std::size_t get_frame_node         = 2;
        inline constexpr std::size_t init                   = 3;
        inline constexpr std::size_t game_init              = 4;
        inline constexpr std::size_t game_done              = 5;
        inline constexpr std::size_t game_restore           = 6;
        inline constexpr std::size_t on_activate            = 7;
        inline constexpr std::size_t on_deactivate          = 8;
        inline constexpr std::size_t is_active              = 9;
        inline constexpr std::size_t game_save_prerequisite = 11;
        inline constexpr std::size_t game_save              = 12;
        inline constexpr std::size_t game_save_dependencies = 13;
        inline constexpr std::size_t game_load_prerequisite = 14;
        inline constexpr std::size_t game_load              = 15;
        inline constexpr std::size_t game_load_dependencies = 16;
        inline constexpr std::size_t entity_invalidate      = 17;
        inline constexpr std::size_t add_on_event           = 18;
        inline constexpr std::size_t is_safe_spawn          = 19;
        inline constexpr std::size_t get_line_intersection  = 20;
        inline constexpr std::size_t hide_area_action       = 21;
        inline constexpr std::size_t recv_message           = 22;
        inline constexpr std::size_t invalidate_relation    = 23;
        inline constexpr std::size_t get_cs_interface       = 24;
        inline constexpr std::size_t get_create_cs_interface = 25;
        inline constexpr std::size_t set_script_sds_slot_id = 27;
        inline constexpr std::size_t set_script_machine     = 28;
        inline constexpr std::size_t update_idle_fx         = 29;
        inline constexpr std::size_t update_idle_rc         = 30;
        inline constexpr std::size_t update                 = 31;
    }

    // C_Actor vtable extension slots (32..49).
    namespace actor_slot
    {
        inline constexpr std::size_t set_pos                     = 32;
        inline constexpr std::size_t set_dir                     = 33;
        inline constexpr std::size_t set_rot                     = 34;
        inline constexpr std::size_t set_scale                   = 35;
        inline constexpr std::size_t get_pos                     = 36;
        inline constexpr std::size_t get_dir                     = 37;
        inline constexpr std::size_t get_rot                     = 38;
        inline constexpr std::size_t get_scale                   = 39;
        inline constexpr std::size_t game_save_prs               = 41;
        inline constexpr std::size_t game_load_prs               = 42;
        inline constexpr std::size_t get_camera_point            = 43;
        inline constexpr std::size_t set_frame                   = 44;
        inline constexpr std::size_t set_owner                   = 45;
        inline constexpr std::size_t get_ap_script_params        = 46;
        inline constexpr std::size_t is_dead                     = 47;
        inline constexpr std::size_t enable_underwater_detection = 48;
        inline constexpr std::size_t get_underwater_status       = 49;
    }

    // C_ActorVehicle vtable extension slots (50..71).
    namespace actor_vehicle_slot
    {
        inline constexpr std::size_t clear                  = 50;
        inline constexpr std::size_t add_seat               = 51;
        inline constexpr std::size_t lock_seat              = 52;
        inline constexpr std::size_t pre_lock_seat          = 53;
        inline constexpr std::size_t unlock_seat            = 54;
        inline constexpr std::size_t is_seat_locked         = 55;
        inline constexpr std::size_t get_seat_count_by_type = 56;
        inline constexpr std::size_t get_seat_count         = 57;
        inline constexpr std::size_t get_human_used_seats   = 58;
        inline constexpr std::size_t get_seat               = 59;
        inline constexpr std::size_t get_seat_by_type_index = 60;
        inline constexpr std::size_t get_free_seat_index    = 61;
        inline constexpr std::size_t get_my_seat_index      = 62;
        inline constexpr std::size_t set_seat_status        = 63;
        inline constexpr std::size_t get_seat_status        = 64;
        inline constexpr std::size_t clear_enter_leave      = 65;
        inline constexpr std::size_t add_enter_leave        = 66;
        inline constexpr std::size_t get_enter_leave_count  = 67;
        inline constexpr std::size_t get_enter_leave        = 68;
        inline constexpr std::size_t disable_action_sit     = 69;
        inline constexpr std::size_t pre_lock_action_sit    = 70;
        inline constexpr std::size_t find_action            = 71;
    }

    // S_BaseSeat / S_CarSeat vtable slots (0..2).
    namespace seat_slot
    {
        inline constexpr std::size_t deleting_dtor = 0;
        inline constexpr std::size_t get_status    = 1;
        inline constexpr std::size_t set_status    = 2;
    }
}
