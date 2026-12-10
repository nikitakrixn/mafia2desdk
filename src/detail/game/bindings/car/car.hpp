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
        // C_Vehicle subobject written by M2DE_CCar_Construct (see
        // ue::game::vehicle::vehicle).
        static constexpr std::ptrdiff_t vehicle_subobject = 0xE0;

        // C_AIController* used by M2DE_CCar_SetSeatStatus.
        static constexpr std::ptrdiff_t ai_controller = 0xF10;

        // Door descriptor vector (begin/end/capacity), entries of 0x1C bytes.
        static constexpr std::ptrdiff_t door_begin    = 0x1048;
        static constexpr std::ptrdiff_t door_end      = 0x1050;
        static constexpr std::ptrdiff_t door_capacity = 0x1058;

        // ai::hear::C_CarEar* created by M2DE_CCar_Construct.
        static constexpr std::ptrdiff_t car_ear = 0x11A8;
    };

    // Door descriptor entries read by M2DE_CCar_GetCarDoorHandlePoint.
    struct door_entry_offsets
    {
        static constexpr std::ptrdiff_t index = 0x18;
    };

    inline constexpr std::size_t door_entry_size = 0x1C;

    struct vtable_slots : actor_vehicle::vtable_slots
    {
    };

    struct functions
    {
        static constexpr std::uintptr_t construct              = 0x0EE6C0; // M2DE_CCar_Construct
        static constexpr std::uintptr_t init_seats             = 0xE1A690; // M2DE_CCar_InitSeats
        static constexpr std::uintptr_t set_seat_status        = 0xE31320; // M2DE_CCar_SetSeatStatus
        static constexpr std::uintptr_t set_seat_mass          = 0xE31290; // M2DE_CCar_SetSeatMass
        static constexpr std::uintptr_t set_seat_owner         = 0x14F3A0; // M2DE_CCar_SetSeatOwner
        static constexpr std::uintptr_t get_owner              = 0x122760; // M2DE_CCar_GetOwner
        static constexpr std::uintptr_t get_door_handle_point  = 0x11C820; // M2DE_CCar_GetCarDoorHandlePoint
        static constexpr std::uintptr_t lock_entry_points      = 0xE22D30; // M2DE_CCar_LockEntryPoints
        static constexpr std::uintptr_t unlock_entry_points    = 0xE37160; // M2DE_CCar_UnlockEntryPoints
        static constexpr std::uintptr_t sound_arrived          = 0xE33C60; // M2DE_CCar_SoundArrived
        static constexpr std::uintptr_t destructor_core        = 0x0F4610; // M2DE_CCar_DestructorCore
    };
}
