#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/actor.hpp"

// DE C_Human2 : public I_Human2 : public C_Actor binding
// (sizeof == 0x318, factory 0x0E, primary vtable RVA 0x18E5188).
namespace m2de::detail::game::bindings::human
{
    inline constexpr std::size_t class_size = 0x318;
    inline constexpr std::uintptr_t vtable_rva = 0x18E5188; // M2DE_VT_CHuman2

    struct offsets : actor::offsets
    {
        static constexpr std::ptrdiff_t current_health = 0x148;
        static constexpr std::ptrdiff_t max_health     = 0x14C;
        static constexpr std::ptrdiff_t is_dead        = 0x161;
    };

    struct vtable_slots : actor::vtable_slots
    {
        static constexpr std::size_t init                         = 3;
        static constexpr std::size_t game_init                    = 4;
        static constexpr std::size_t game_done                    = 5;
        static constexpr std::size_t game_restore                 = 6;
        static constexpr std::size_t on_activate                  = 7;
        static constexpr std::size_t on_deactivate                = 8;
        static constexpr std::size_t set_pos                      = 32;
        static constexpr std::size_t set_dir                      = 33;
        static constexpr std::size_t set_rot                      = 34;
        static constexpr std::size_t set_scale                    = 35;
        static constexpr std::size_t get_pos                      = 36;
        static constexpr std::size_t get_dir                      = 37;
        static constexpr std::size_t get_rot                      = 38;
        static constexpr std::size_t get_scale                    = 39;
        static constexpr std::size_t get_camera_point             = 43;
        static constexpr std::size_t tick_pre_physics             = 50;
        static constexpr std::size_t tick_post_physics            = 51;
        static constexpr std::size_t change_model_complete        = 55;
        static constexpr std::size_t change_model                 = 56;
        static constexpr std::size_t set_burned_model             = 57;
        static constexpr std::size_t recover_from_burned_model    = 58;
        static constexpr std::size_t force_update_visual          = 59;
        static constexpr std::size_t get_model_name_by_shop_id    = 60;
        static constexpr std::size_t get_current_model_shop_id    = 61;
        static constexpr std::size_t enable_anim_fps_lod          = 62;
        static constexpr std::size_t anim_fps_lod_enabled         = 63;
        static constexpr std::size_t get_pos_request              = 64;
        static constexpr std::size_t get_dir_request              = 65;
        static constexpr std::size_t get_tm_request               = 66;
        // DE-only virtual: no counterpart in the reference slot layout.
        static constexpr std::size_t query_physics_body_zone      = 67;
        static constexpr std::size_t get_velocity                 = 68;
        static constexpr std::size_t is_in_cover                  = 69;
        static constexpr std::size_t is_fighting                  = 70;
        static constexpr std::size_t is_dragging_body_v           = 71;
        static constexpr std::size_t get_rigid_body               = 72;
        static constexpr std::size_t spawn                        = 73;
        static constexpr std::size_t set_transparency             = 75;
        static constexpr std::size_t get_transparency             = 76;
        static constexpr std::size_t set_transparency_target      = 77;
        static constexpr std::size_t set_dirt_blend               = 78;
        static constexpr std::size_t custom_request               = 79;
        static constexpr std::size_t set_color                    = 80;
        static constexpr std::size_t get_color                    = 81;
        static constexpr std::size_t do_damage                    = 82;
        static constexpr std::size_t are_controls_locked          = 83;
        static constexpr std::size_t is_processed_by_render       = 84;
        static constexpr std::size_t get_underwater_detection_enabled = 85;
        static constexpr std::size_t init_colours                 = 86;
        static constexpr std::size_t get_duplicated_material_guid = 87;
        static constexpr std::size_t link_object                  = 88;
        static constexpr std::size_t unlink_object                = 89;
        static constexpr std::size_t lock_controls                = 90;
        static constexpr std::size_t is_control_lock_finished     = 91;
        static constexpr std::size_t set_player_ctrl_style        = 92;
        static constexpr std::size_t get_player_ctrl_style        = 93;
        static constexpr std::size_t is_player_movement           = 94;
        static constexpr std::size_t can_player_take_cover        = 95;
        static constexpr std::size_t set_fight_ability            = 96;
        static constexpr std::size_t set_fight_control_style      = 97;
        static constexpr std::size_t set_fight_hint               = 98;
        static constexpr std::size_t set_fight_grab_time_scale    = 99;
        static constexpr std::size_t set_forced_drop_weapon       = 100;
        static constexpr std::size_t get_gui_controller           = 101;
        static constexpr std::size_t is_crouch                    = 102;
        static constexpr std::size_t is_crouch_or_drag            = 103;
        static constexpr std::size_t process_notification         = 104;
        static constexpr std::size_t update_anim_set_from_weapon  = 105;
        static constexpr std::size_t process_notification_camera  = 106;
        static constexpr std::size_t process_notification_ffx     = 107;
        static constexpr std::size_t coat_enabled                 = 108;
    };

    struct functions
    {
        static constexpr std::uintptr_t get_health     = 0xDA3C30; // M2DE_CHuman_GetHealth
        static constexpr std::uintptr_t get_health_max = 0xDA3C50; // M2DE_CHuman_GetHealthMax
        static constexpr std::uintptr_t is_dead        = 0x0C4690; // M2DE_CHuman_IsDead

        static constexpr std::uintptr_t lock_controls             = 0xDB1B30; // M2DE_CHuman2_LockControls
        static constexpr std::uintptr_t set_fight_ability         = 0xDCFCD0; // M2DE_CHuman2_SetFightAbility
        static constexpr std::uintptr_t set_fight_control_style   = 0xDCFCE0; // M2DE_CHuman2_SetFightControlStyle
        static constexpr std::uintptr_t set_fight_hint            = 0xDCFD00; // M2DE_CHuman2_SetFightHint
        static constexpr std::uintptr_t set_fight_grab_time_scale = 0xDCFCF0; // M2DE_CHuman2_SetFightGrabTimeScale
        static constexpr std::uintptr_t set_forced_drop_weapon    = 0xDCFD40; // M2DE_CHuman2_SetForcedDropWeapon
        static constexpr std::uintptr_t process_notification      = 0xDBF530; // M2DE_CHuman2_ProcessNotification
    };

    struct car_wrapper_functions
    {
        static constexpr std::uintptr_t change_seat          = 0xD83EE0; // M2DE_CHuman2CarWrapper_ChangeSeat
        static constexpr std::uintptr_t end_drive            = 0xD968F0; // M2DE_CHuman2CarWrapper_EndDrive
        static constexpr std::uintptr_t get_in               = 0xDA4C80; // M2DE_CHuman2CarWrapper_GetIn
        static constexpr std::uintptr_t get_out              = 0xDA7050; // M2DE_CHuman2CarWrapper_GetOut
        static constexpr std::uintptr_t get_owner_seat_index = 0xDA8DA0; // M2DE_CHuman2CarWrapper_GetOwnerSeatIndex
        static constexpr std::uintptr_t reserve_seat         = 0xDC4470; // M2DE_CHuman2CarWrapper_ReserveSeat
        static constexpr std::uintptr_t start_drive          = 0xDD35F0; // M2DE_CHuman2CarWrapper_StartDrive
    };
}
