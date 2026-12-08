#pragma once

#include <cstdint>

// Confirmed function RVAs in Mafia II: Definitive Edition
// (image base 0x140000000, SizeOfImage 0x3898000).
namespace m2de::detail::game::functions
{
    namespace entity
    {
        inline constexpr std::uintptr_t construct                = 0x38FD70; // M2DE_CEntity_Construct
        inline constexpr std::uintptr_t scalar_deleting_dtor     = 0x39F310; // M2DE_CEntity_ScalarDeletingDestructor
        inline constexpr std::uintptr_t get_entity_type          = 0x0B4290; // M2DE_CEntity_GetEntityType
        inline constexpr std::uintptr_t get_frame_node           = 0x0B42C0; // M2DE_CEntity_GetFrameNode
        inline constexpr std::uintptr_t init                     = 0x3AF940; // M2DE_CEntity_Init
        inline constexpr std::uintptr_t game_init                = 0x3A8B90; // M2DE_CEntity_GameInit
        inline constexpr std::uintptr_t game_done                = 0x3A7530; // M2DE_CEntity_GameDone
        inline constexpr std::uintptr_t game_restore             = 0x3AA870; // M2DE_CEntity_GameRestore
        inline constexpr std::uintptr_t on_activate              = 0x3B2450; // M2DE_CEntity_OnActivate
        inline constexpr std::uintptr_t on_deactivate            = 0x3B26B0; // M2DE_CEntity_OnDeactivate
        inline constexpr std::uintptr_t is_active                = 0x3B0430; // M2DE_CEntity_IsActive
        inline constexpr std::uintptr_t game_save_prerequisite   = 0x3AB450; // M2DE_CEntity_GameSavePrerequisite
        inline constexpr std::uintptr_t game_save                = 0x3AAD90; // M2DE_CEntity_GameSave
        inline constexpr std::uintptr_t game_save_dependencies   = 0x3AB0A0; // M2DE_CEntity_GameSaveDependencies
        inline constexpr std::uintptr_t game_load_prerequisite   = 0x3AA460; // M2DE_CEntity_GameLoadPrerequisite
        inline constexpr std::uintptr_t game_load                = 0x3A9890; // M2DE_CEntity_GameLoad
        inline constexpr std::uintptr_t game_load_dependencies   = 0x3A9D00; // M2DE_CEntity_GameLoadDependencies
        inline constexpr std::uintptr_t entity_invalidate        = 0x3A6690; // M2DE_CEntity_EntityInvalidate
        inline constexpr std::uintptr_t add_on_event             = 0x3A0B30; // M2DE_CEntity_AddOnEvent
        inline constexpr std::uintptr_t is_safe_spawn            = 0x0B42E0; // M2DE_CEntity_IsSafeSpawn
        inline constexpr std::uintptr_t get_line_intersection    = 0x3ADC00; // M2DE_CEntity_GetLineIntersection
        inline constexpr std::uintptr_t hide_area_action         = 0x3AF750; // M2DE_CEntity_HideAreaAction
        inline constexpr std::uintptr_t recv_message             = 0x3B6440; // M2DE_CEntity_RecvMessage
        inline constexpr std::uintptr_t invalidate_relation      = 0x3B0400; // M2DE_CEntity_InvalidateRelation
        inline constexpr std::uintptr_t get_cs_interface         = 0x0B42B0; // M2DE_CEntity_GetCsInterface
        inline constexpr std::uintptr_t get_create_cs_interface  = 0x0B42A0; // M2DE_CEntity_GetCreateCsInterface
        inline constexpr std::uintptr_t set_script_sds_slot_id   = 0x0C99E0; // M2DE_CEntity_SetScriptSDSSlotId
        inline constexpr std::uintptr_t set_script_machine       = 0x0C99D0; // M2DE_CEntity_SetScriptMachine
        inline constexpr std::uintptr_t update_idle_fx           = 0x0B4450; // M2DE_CEntity_UpdateIdleFX
        inline constexpr std::uintptr_t update_idle_rc           = 0x0B4460; // M2DE_CEntity_UpdateIdleRC
        inline constexpr std::uintptr_t update                   = 0x3BCE00; // M2DE_CEntity_Update
    }

    namespace actor
    {
        inline constexpr std::uintptr_t construct                   = 0x38FB30; // M2DE_CActor_Construct
        inline constexpr std::uintptr_t destructor                  = 0x39EE40; // M2DE_CActor_Destructor
        inline constexpr std::uintptr_t get_entity_type             = 0x0C2F00; // M2DE_CActor_GetEntityType
        inline constexpr std::uintptr_t get_frame_node              = 0x0C3390; // M2DE_CActor_GetFrameNode
        inline constexpr std::uintptr_t game_init                   = 0x3A78C0; // M2DE_CActor_GameInit
        inline constexpr std::uintptr_t game_done                   = 0x3A7100; // M2DE_CActor_GameDone
        inline constexpr std::uintptr_t game_restore                = 0x3AA7E0; // M2DE_CActor_GameRestore
        inline constexpr std::uintptr_t on_activate                 = 0x3B2280; // M2DE_CActor_OnActivate
        inline constexpr std::uintptr_t on_deactivate               = 0x3B24A0; // M2DE_CActor_OnDeactivate
        inline constexpr std::uintptr_t update                      = 0x3BCDF0; // M2DE_CActor_Update
        inline constexpr std::uintptr_t set_pos                     = 0x3B9660; // M2DE_CActor_SetPos
        inline constexpr std::uintptr_t set_dir                     = 0x3B8F20; // M2DE_CActor_SetDir
        inline constexpr std::uintptr_t set_rot                     = 0x3B98C0; // M2DE_CActor_SetRot
        inline constexpr std::uintptr_t set_scale                   = 0x3B99B0; // M2DE_CActor_SetScale
        inline constexpr std::uintptr_t get_pos                     = 0x122E90; // M2DE_CActor_GetPos
        inline constexpr std::uintptr_t get_dir                     = 0x11D920; // M2DE_CActor_GetDir
        inline constexpr std::uintptr_t get_rot                     = 0x123810; // M2DE_CActor_GetRot
        inline constexpr std::uintptr_t get_scale                   = 0x1239C0; // M2DE_CActor_GetScale
        inline constexpr std::uintptr_t get_camera_point            = 0x11C7E0; // M2DE_CActor_GetCameraPoint
        inline constexpr std::uintptr_t set_frame                   = 0x3B91B0; // M2DE_CActor_SetFrame
        inline constexpr std::uintptr_t set_owner                   = 0x14E920; // M2DE_CActor_SetOwner
        inline constexpr std::uintptr_t get_ap_script_params        = 0x0C2DA0; // M2DE_CActor_GetAPScriptParams
        inline constexpr std::uintptr_t is_dead                     = 0x12A080; // M2DE_CActor_IsDead
        inline constexpr std::uintptr_t enable_underwater_detection = 0x10F2C0; // M2DE_CActor_EnableUnderwaterDetection
        inline constexpr std::uintptr_t get_underwater_status       = 0x124E30; // M2DE_CActor_GetUnderwaterStatus
    }

    namespace actor_vehicle
    {
        inline constexpr std::uintptr_t construct                = 0xC0EB10; // M2DE_CActorVehicle_Construct
        inline constexpr std::uintptr_t destructor               = 0xC160E0; // M2DE_CActorVehicle_Destructor
        inline constexpr std::uintptr_t scalar_deleting_dtor     = 0xC1AA10; // M2DE_CActorVehicle_ScalarDeletingDestructor
        inline constexpr std::uintptr_t clear                    = 0xC22A80; // M2DE_CActorVehicle_Clear
        inline constexpr std::uintptr_t add_seat                 = 0xC1FC60; // M2DE_CActorVehicle_AddSeat
        inline constexpr std::uintptr_t lock_seat                = 0xC428B0; // M2DE_CActorVehicle_LockSeat
        inline constexpr std::uintptr_t pre_lock_seat            = 0xC480B0; // M2DE_CActorVehicle_PreLockSeat
        inline constexpr std::uintptr_t unlock_seat              = 0xC5B4F0; // M2DE_CActorVehicle_UnlockSeat
        inline constexpr std::uintptr_t is_seat_locked           = 0xC40450; // M2DE_CActorVehicle_IsSeatLocked
        inline constexpr std::uintptr_t get_seat_count_by_type   = 0xC39FF0; // M2DE_CActorVehicle_GetSeatCountByType
        inline constexpr std::uintptr_t get_seat_count           = 0xC3A060; // M2DE_CActorVehicle_GetSeatCount
        inline constexpr std::uintptr_t get_human_used_seats     = 0xC359E0; // M2DE_CActorVehicle_GetHumanUsedSeatCount
        inline constexpr std::uintptr_t get_seat                 = 0xC39F90; // M2DE_CActorVehicle_GetSeat
        inline constexpr std::uintptr_t get_seat_by_type_index   = 0xC39FC0; // M2DE_CActorVehicle_GetSeatByTypeAndIndex
        inline constexpr std::uintptr_t get_free_seat_index      = 0xC35790; // M2DE_CActorVehicle_GetFreeSeatIndex
        inline constexpr std::uintptr_t get_my_seat_index        = 0xC36DE0; // M2DE_CActorVehicle_GetMySeatIndex
        inline constexpr std::uintptr_t set_seat_status          = 0xC546A0; // M2DE_CActorVehicle_SetSeatStatus
        inline constexpr std::uintptr_t get_seat_status          = 0xC3A080; // M2DE_CActorVehicle_GetSeatStatus
        inline constexpr std::uintptr_t clear_enter_leave        = 0x1037A0; // M2DE_CActorVehicle_ClearEnterLeave
        inline constexpr std::uintptr_t add_enter_leave          = 0xC1E9E0; // M2DE_CActorVehicle_AddEnterLeave
        inline constexpr std::uintptr_t get_enter_leave_count    = 0x11E130; // M2DE_CActorVehicle_GetEnterLeaveCount
        inline constexpr std::uintptr_t get_enter_leave          = 0x11E110; // M2DE_CActorVehicle_GetEnterLeave
        inline constexpr std::uintptr_t disable_action_sit       = 0xC2CCE0; // M2DE_CActorVehicle_DisableActionSit
        inline constexpr std::uintptr_t pre_lock_action_sit      = 0xC47FE0; // M2DE_CActorVehicle_PreLockActionSit
        inline constexpr std::uintptr_t find_action              = 0xC2EEF0; // M2DE_CActorVehicle_FindAction
    }

    namespace seat
    {
        inline constexpr std::uintptr_t base_construct_default   = 0xC13CA0; // M2DE_S_BaseSeat_ConstructDefault
        inline constexpr std::uintptr_t base_construct           = 0xC13C40; // M2DE_S_BaseSeat_Construct
        inline constexpr std::uintptr_t base_deleting_dtor       = 0xC1C2A0; // M2DE_S_BaseSeat_ScalarDeletingDestructor
        inline constexpr std::uintptr_t get_status               = 0xC3A0B0; // M2DE_S_BaseSeat_GetStatus
        inline constexpr std::uintptr_t set_status               = 0xC546D0; // M2DE_S_BaseSeat_SetStatus
        inline constexpr std::uintptr_t car_construct            = 0xDF3A40; // M2DE_S_CarSeat_Construct
        inline constexpr std::uintptr_t car_deleting_dtor        = 0xDF9420; // M2DE_S_CarSeat_ScalarDeletingDestructor
    }

    namespace car
    {
        inline constexpr std::uintptr_t init_seats               = 0xE1A690; // M2DE_CCar_InitSeats
        inline constexpr std::uintptr_t set_seat_status          = 0xE31320; // M2DE_CCar_SetSeatStatus
        inline constexpr std::uintptr_t set_seat_mass            = 0xE31290; // M2DE_CCar_SetSeatMass
        inline constexpr std::uintptr_t set_seat_owner           = 0x14F3A0; // M2DE_CCar_SetSeatOwner
        inline constexpr std::uintptr_t get_owner                = 0x122760; // M2DE_CCar_GetOwner
        inline constexpr std::uintptr_t get_door_handle_point    = 0x11C820; // M2DE_CCar_GetCarDoorHandlePoint
        inline constexpr std::uintptr_t lock_entry_points        = 0xE22D30; // M2DE_CCar_LockEntryPoints
        inline constexpr std::uintptr_t unlock_entry_points      = 0xE37160; // M2DE_CCar_UnlockEntryPoints
        inline constexpr std::uintptr_t vehicle_add_weight       = 0x47D820; // M2DE_CVehicle_AddWeight
    }

    namespace human_car_wrapper
    {
        inline constexpr std::uintptr_t change_seat              = 0xD83EE0; // M2DE_CHuman2CarWrapper_ChangeSeat
        inline constexpr std::uintptr_t end_drive                = 0xD968F0; // M2DE_CHuman2CarWrapper_EndDrive
        inline constexpr std::uintptr_t get_in                   = 0xDA4C80; // M2DE_CHuman2CarWrapper_GetIn
        inline constexpr std::uintptr_t get_out                  = 0xDA7050; // M2DE_CHuman2CarWrapper_GetOut
        inline constexpr std::uintptr_t get_owner_seat_index     = 0xDA8DA0; // M2DE_CHuman2CarWrapper_GetOwnerSeatIndex
        inline constexpr std::uintptr_t reserve_seat             = 0xDC4470; // M2DE_CHuman2CarWrapper_ReserveSeat
        inline constexpr std::uintptr_t start_drive              = 0xDD35F0; // M2DE_CHuman2CarWrapper_StartDrive
    }
}
