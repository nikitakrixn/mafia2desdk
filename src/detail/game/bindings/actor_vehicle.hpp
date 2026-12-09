#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/actor.hpp"

// DE C_ActorVehicle : public C_Actor binding (base extent == 0xE0, primary vtable RVA 0x18CFE50).
namespace m2de::detail::game::bindings::actor_vehicle
{
    inline constexpr std::size_t class_size = 0xE0;
    inline constexpr std::uintptr_t vtable_rva = 0x18CFE50; // M2DE_VT_CActorVehicle (72 slots)

    struct offsets : actor::offsets
    {
        static constexpr std::ptrdiff_t seats_begin          = 0xB0;
        static constexpr std::ptrdiff_t seats_end            = 0xB8;
        static constexpr std::ptrdiff_t seats_capacity       = 0xC0;
        static constexpr std::ptrdiff_t enter_leave_begin    = 0xC8;
        static constexpr std::ptrdiff_t enter_leave_end      = 0xD0;
        static constexpr std::ptrdiff_t enter_leave_capacity = 0xD8;
    };

    // S_BusEnterLeave records are 0x18 bytes each.
    inline constexpr std::size_t enter_leave_entry_size = 0x18;

    struct vtable_slots : actor::vtable_slots
    {
        static constexpr std::size_t clear                  = 50;
        static constexpr std::size_t add_seat               = 51;
        static constexpr std::size_t lock_seat              = 52;
        static constexpr std::size_t pre_lock_seat          = 53;
        static constexpr std::size_t unlock_seat            = 54;
        static constexpr std::size_t is_seat_locked         = 55;
        static constexpr std::size_t get_seat_count_by_type = 56;
        static constexpr std::size_t get_seat_count         = 57;
        static constexpr std::size_t get_human_used_seats   = 58;
        static constexpr std::size_t get_seat               = 59;
        static constexpr std::size_t get_seat_by_type_index = 60;
        static constexpr std::size_t get_free_seat_index    = 61;
        static constexpr std::size_t get_my_seat_index      = 62;
        static constexpr std::size_t set_seat_status        = 63;
        static constexpr std::size_t get_seat_status        = 64;
        static constexpr std::size_t clear_enter_leave      = 65;
        static constexpr std::size_t add_enter_leave        = 66;
        static constexpr std::size_t get_enter_leave_count  = 67;
        static constexpr std::size_t get_enter_leave        = 68;
        static constexpr std::size_t disable_action_sit     = 69;
        static constexpr std::size_t pre_lock_action_sit    = 70;
        static constexpr std::size_t find_action            = 71;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct              = 0xC0EB10; // M2DE_CActorVehicle_Construct
        static constexpr std::uintptr_t destructor             = 0xC160E0; // M2DE_CActorVehicle_Destructor
        static constexpr std::uintptr_t scalar_deleting_dtor   = 0xC1AA10; // M2DE_CActorVehicle_ScalarDeletingDestructor
        static constexpr std::uintptr_t clear                  = 0xC22A80; // M2DE_CActorVehicle_Clear
        static constexpr std::uintptr_t add_seat               = 0xC1FC60; // M2DE_CActorVehicle_AddSeat
        static constexpr std::uintptr_t lock_seat              = 0xC428B0; // M2DE_CActorVehicle_LockSeat
        static constexpr std::uintptr_t pre_lock_seat          = 0xC480B0; // M2DE_CActorVehicle_PreLockSeat
        static constexpr std::uintptr_t unlock_seat            = 0xC5B4F0; // M2DE_CActorVehicle_UnlockSeat
        static constexpr std::uintptr_t is_seat_locked         = 0xC40450; // M2DE_CActorVehicle_IsSeatLocked
        static constexpr std::uintptr_t get_seat_count_by_type = 0xC39FF0; // M2DE_CActorVehicle_GetSeatCountByType
        static constexpr std::uintptr_t get_seat_count         = 0xC3A060; // M2DE_CActorVehicle_GetSeatCount
        static constexpr std::uintptr_t get_human_used_seats   = 0xC359E0; // M2DE_CActorVehicle_GetHumanUsedSeatCount
        static constexpr std::uintptr_t get_seat               = 0xC39F90; // M2DE_CActorVehicle_GetSeat
        static constexpr std::uintptr_t get_seat_by_type_index = 0xC39FC0; // M2DE_CActorVehicle_GetSeatByTypeAndIndex
        static constexpr std::uintptr_t get_free_seat_index    = 0xC35790; // M2DE_CActorVehicle_GetFreeSeatIndex
        static constexpr std::uintptr_t get_my_seat_index      = 0xC36DE0; // M2DE_CActorVehicle_GetMySeatIndex
        static constexpr std::uintptr_t set_seat_status        = 0xC546A0; // M2DE_CActorVehicle_SetSeatStatus
        static constexpr std::uintptr_t get_seat_status        = 0xC3A080; // M2DE_CActorVehicle_GetSeatStatus
        static constexpr std::uintptr_t clear_enter_leave      = 0x1037A0; // M2DE_CActorVehicle_ClearEnterLeave
        static constexpr std::uintptr_t add_enter_leave        = 0xC1E9E0; // M2DE_CActorVehicle_AddEnterLeave
        static constexpr std::uintptr_t get_enter_leave_count  = 0x11E130; // M2DE_CActorVehicle_GetEnterLeaveCount
        static constexpr std::uintptr_t get_enter_leave        = 0x11E110; // M2DE_CActorVehicle_GetEnterLeave
        static constexpr std::uintptr_t disable_action_sit     = 0xC2CCE0; // M2DE_CActorVehicle_DisableActionSit
        static constexpr std::uintptr_t pre_lock_action_sit    = 0xC47FE0; // M2DE_CActorVehicle_PreLockActionSit
        static constexpr std::uintptr_t find_action            = 0xC2EEF0; // M2DE_CActorVehicle_FindAction
    };
}
