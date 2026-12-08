#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/actor_vehicle.hpp"

// DE C_Car : public C_ActorVehicle binding (primary vtable RVA 0x1850030).
namespace m2de::detail::game::bindings::car
{
    inline constexpr std::uintptr_t vtable_rva = 0x1850030; // M2DE_VT_CCar

    struct offsets : actor_vehicle::offsets
    {
        static constexpr std::ptrdiff_t vehicle_subobject = 0xE0;
    };

    struct vtable_slots : actor_vehicle::vtable_slots
    {
    };

    struct functions
    {
        static constexpr std::uintptr_t init_seats            = 0xE1A690; // M2DE_CCar_InitSeats
        static constexpr std::uintptr_t set_seat_status       = 0xE31320; // M2DE_CCar_SetSeatStatus
        static constexpr std::uintptr_t set_seat_mass         = 0xE31290; // M2DE_CCar_SetSeatMass
        static constexpr std::uintptr_t set_seat_owner        = 0x14F3A0; // M2DE_CCar_SetSeatOwner
        static constexpr std::uintptr_t get_owner             = 0x122760; // M2DE_CCar_GetOwner
        static constexpr std::uintptr_t get_door_handle_point = 0x11C820; // M2DE_CCar_GetCarDoorHandlePoint
        static constexpr std::uintptr_t lock_entry_points     = 0xE22D30; // M2DE_CCar_LockEntryPoints
        static constexpr std::uintptr_t unlock_entry_points   = 0xE37160; // M2DE_CCar_UnlockEntryPoints
        static constexpr std::uintptr_t vehicle_add_weight    = 0x47D820; // M2DE_CVehicle_AddWeight
    };
}
