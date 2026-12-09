#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/human.hpp"

// DE C_Player2 : public C_Human2 binding
// (sizeof == 0x528, factory 0x10, primary vtable RVA 0x184C060).
namespace m2de::detail::game::bindings::player
{
    inline constexpr std::size_t class_size = 0x528;
    inline constexpr std::uintptr_t vtable_rva = 0x184C060; // M2DE_VT_CPlayer

    struct offsets : human::offsets
    {
    };

    // Slots where C_Player2 overrides C_Human2 (verified slot by slot against
    // the reference vtable; all other slots are inherited unchanged).
    struct vtable_slots : human::vtable_slots
    {
        static constexpr std::size_t game_init                    = 4;
        static constexpr std::size_t game_done                    = 5;
        static constexpr std::size_t game_restore                 = 6;
        static constexpr std::size_t on_activate                  = 7;
        static constexpr std::size_t on_deactivate                = 8;
        static constexpr std::size_t game_save                    = 12;
        static constexpr std::size_t game_load                    = 15;
        static constexpr std::size_t recv_message                 = 22;
        static constexpr std::size_t invalidate_relation          = 23;
        static constexpr std::size_t set_pos                      = 32;
        static constexpr std::size_t tick_pre_physics             = 50;
        static constexpr std::size_t tick_post_physics            = 51;
        static constexpr std::size_t get_dir_request              = 65;
        static constexpr std::size_t get_tm_request               = 66;
        static constexpr std::size_t is_in_cover                  = 69;
        static constexpr std::size_t is_fighting                  = 70;
        static constexpr std::size_t is_dragging_body             = 71;
        static constexpr std::size_t custom_request               = 79;
        static constexpr std::size_t do_damage                    = 82;
        static constexpr std::size_t are_controls_locked          = 83;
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
        static constexpr std::size_t get_rigid_body               = 109;
    };

    struct functions
    {
        static constexpr std::uintptr_t game_init                   = 0x0C2510; // M2DE_CPlayer_GameInit
        static constexpr std::uintptr_t game_done                   = 0x0C23C0; // M2DE_CPlayer_GameDone
        static constexpr std::uintptr_t game_restore                = 0x0C29D0; // M2DE_CPlayer_GameRestore
        static constexpr std::uintptr_t on_activate                 = 0x0C5E80; // M2DE_CPlayer_OnActivate
        static constexpr std::uintptr_t on_deactivate               = 0x0C61A0; // M2DE_CPlayer_OnDeactivate
        static constexpr std::uintptr_t game_save                   = 0x0C2BF0; // M2DE_CPlayer_GameSave
        static constexpr std::uintptr_t game_load                   = 0x0C2770; // M2DE_CPlayer_GameLoad
        static constexpr std::uintptr_t recv_message                = 0x0C7520; // M2DE_CPlayer_RecvMessage
        static constexpr std::uintptr_t invalidate_relation         = 0x0C4250; // M2DE_CPlayer_InvalidateRelation
        static constexpr std::uintptr_t set_pos                     = 0x0C9950; // M2DE_CPlayer_SetPos
        static constexpr std::uintptr_t tick_pre_physics            = 0x0CC620; // M2DE_CPlayer_TickPrePhysics
        static constexpr std::uintptr_t tick_post_physics           = 0x0CC570; // M2DE_CPlayer_TickPostPhysics
        static constexpr std::uintptr_t get_dir_request             = 0x0C35A0; // M2DE_CPlayer_GetDirRequest
        static constexpr std::uintptr_t get_tm_request              = 0x0C3150; // M2DE_CPlayer_GetTMRequest
        static constexpr std::uintptr_t is_in_cover                 = 0x0C4760; // M2DE_CPlayer_IsInCover
        static constexpr std::uintptr_t is_fighting                 = 0x0C4710; // M2DE_CPlayer_IsFighting
        static constexpr std::uintptr_t is_dragging_body            = 0x0C4700; // M2DE_CPlayer_IsDraggingBody
        static constexpr std::uintptr_t custom_request              = 0x0BFD20; // M2DE_CPlayer_CustomRequest
        static constexpr std::uintptr_t do_damage                   = 0x0C00B0; // M2DE_CPlayer_DoDamage
        static constexpr std::uintptr_t are_controls_locked         = 0x0BD8C0; // M2DE_CPlayer_AreControlsLocked
        static constexpr std::uintptr_t lock_controls               = 0x0C52D0; // M2DE_CPlayer_LockControls
        static constexpr std::uintptr_t is_control_lock_finished    = 0x0C4560; // M2DE_CPlayer_IsControlLockFinished
        static constexpr std::uintptr_t set_player_ctrl_style       = 0x0C98C0; // M2DE_CPlayer_SetPlayerCtrlStyle
        static constexpr std::uintptr_t get_player_ctrl_style       = 0x0C3590; // M2DE_CPlayer_GetPlayerCtrlStyle
        static constexpr std::uintptr_t is_player_movement          = 0x0C47F0; // M2DE_CPlayer_IsPlayerMovement
        static constexpr std::uintptr_t can_player_take_cover       = 0x0BD950; // M2DE_CPlayer_CanPlayerTakeCover
        static constexpr std::uintptr_t set_fight_ability           = 0x0C9240; // M2DE_CPlayer_SetFightAbility
        static constexpr std::uintptr_t set_fight_control_style     = 0x0C9280; // M2DE_CPlayer_SetFightControlStyle
        static constexpr std::uintptr_t set_fight_hint              = 0x0C92C0; // M2DE_CPlayer_SetFightHint
        static constexpr std::uintptr_t set_fight_grab_time_scale   = 0x0C92A0; // M2DE_CPlayer_SetFightGrabTimeScale
        static constexpr std::uintptr_t set_forced_drop_weapon      = 0x0C9300; // M2DE_CPlayer_SetForcedDropWeapon
        static constexpr std::uintptr_t get_gui_controller          = 0x0C33B0; // M2DE_CPlayer_GetGuiController
        static constexpr std::uintptr_t is_crouch                   = 0x0C4640; // M2DE_CPlayer_IsCrouch
        static constexpr std::uintptr_t is_crouch_or_drag           = 0x0C4650; // M2DE_CPlayer_IsCrouchOrDrag
        static constexpr std::uintptr_t process_notification        = 0x0C6F00; // M2DE_CPlayer_ProcessNotification
        static constexpr std::uintptr_t update_anim_set_from_weapon = 0x0CE850; // M2DE_CPlayer_UpdateAnimSetFromWeapon
        static constexpr std::uintptr_t process_notification_camera = 0x0C6F40; // M2DE_CPlayer_ProcessNotificationCamera
        static constexpr std::uintptr_t process_notification_ffx    = 0x0C7040; // M2DE_CPlayer_ProcessNotificationFFX
        static constexpr std::uintptr_t coat_enabled                = 0x0BEF00; // M2DE_CPlayer_CoatEnabled
        static constexpr std::uintptr_t get_rigid_body              = 0x0C3680; // M2DE_CPlayer_GetRigidBody
    };

    // Static player-stat struct `g_M2DE_PlayerData` at RVA 0x1CA1B38.
    struct player_data_offsets
    {
        static constexpr std::ptrdiff_t max_health = 0x00;
    };
}
