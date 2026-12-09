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
        // C_Vehicle subobject written by M2DE_CCar_Construct (vtable
        // M2DE_VT_CCar_Vehicle_PhThingDeform at this address).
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

    // ai::hear::C_CarEar, a 0x20-byte member object at offsets::car_ear.
    struct ear
    {
        static constexpr std::size_t class_size = 0x20;
        static constexpr std::uintptr_t vtable_rva = 0x184FE68; // M2DE_VT_CCarEar

        struct offsets
        {
            static constexpr std::ptrdiff_t owner = 0x18; // C_Car*
        };

        struct vtable_slots
        {
            static constexpr std::size_t deleting_dtor     = 0;
            static constexpr std::size_t get_pos           = 1;
            static constexpr std::size_t get_volume_limit  = 2;
            static constexpr std::size_t use_complex_scene = 3;
            static constexpr std::size_t recognize         = 4;
        };

        struct functions
        {
            static constexpr std::uintptr_t get_pos           = 0x10513F0; // M2DE_CCarEar_GetPos
            static constexpr std::uintptr_t get_volume_limit  = 0x1051BC0; // M2DE_CCarEar_GetVolumeLimit
            static constexpr std::uintptr_t use_complex_scene = 0x1072140; // M2DE_CCarEar_UseComplexScene
            static constexpr std::uintptr_t recognize         = 0x1067DA0; // M2DE_CCarEar_Recognize
        };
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

    // Secondary vtable of the C_Vehicle subobject at offsets::vehicle_subobject.
    // It begins at RVA 0x1850298 and is not part of the C_Car primary vtable.
    struct vehicle_vtable
    {
        static constexpr std::uintptr_t vtable_rva = 0x1850298; // M2DE_VT_CCar_Vehicle_PhThingDeform

        struct vtable_slots
        {
            static constexpr std::size_t deleting_dtor = 0; // adjustor thunk to C_Car::~C_Car
            static constexpr std::size_t on_save_part  = 1;
        };
    };

    // C_CarContactEvaluator, a 0x18-byte member at +0x1224.
    struct contact_evaluator
    {
        static constexpr std::ptrdiff_t offset_in_car = 0x1224;
        static constexpr std::size_t class_size = 0x18;
        static constexpr std::uintptr_t construct = 0xDF15E0; // M2DE_CCarContactEvaluator_Construct
    };

    struct functions
    {
        static constexpr std::uintptr_t construct             = 0x0EE6C0; // M2DE_CCar_Construct
        static constexpr std::uintptr_t init_seats            = 0xE1A690; // M2DE_CCar_InitSeats
        static constexpr std::uintptr_t set_seat_status       = 0xE31320; // M2DE_CCar_SetSeatStatus
        static constexpr std::uintptr_t set_seat_mass         = 0xE31290; // M2DE_CCar_SetSeatMass
        static constexpr std::uintptr_t set_seat_owner        = 0x14F3A0; // M2DE_CCar_SetSeatOwner
        static constexpr std::uintptr_t get_owner             = 0x122760; // M2DE_CCar_GetOwner
        static constexpr std::uintptr_t get_door_handle_point = 0x11C820; // M2DE_CCar_GetCarDoorHandlePoint
        static constexpr std::uintptr_t lock_entry_points     = 0xE22D30; // M2DE_CCar_LockEntryPoints
        static constexpr std::uintptr_t unlock_entry_points   = 0xE37160; // M2DE_CCar_UnlockEntryPoints
        static constexpr std::uintptr_t on_save_part          = 0x4AFD70; // M2DE_CVehicle_OnSavePart
        static constexpr std::uintptr_t sound_arrived          = 0xE33C60; // M2DE_CCar_SoundArrived
    };

    // C_CarHearSoundMessage posted by M2DE_CCar_SoundArrived.
    struct hear_sound_message
    {
        static constexpr std::uintptr_t vtable_rva = 0x18E8B80; // M2DE_VT_CCarHearSoundMessage
        static constexpr std::uint32_t message_id = 0x120001;

        struct vtable_slots
        {
            static constexpr std::size_t deleting_dtor = 0;
            static constexpr std::size_t game_save     = 5;
            static constexpr std::size_t game_load     = 6;
        };

        struct functions
        {
            static constexpr std::uintptr_t game_save = 0x391450; // M2DE_C_EntityMessage_GameSave
            static constexpr std::uintptr_t game_load = 0x3914D0; // M2DE_C_EntityMessage_GameLoad
        };
    };

    // C_Vehicle subobject functions (the subobject starts at offsets::vehicle_subobject).
    struct vehicle_functions
    {
        static constexpr std::uintptr_t construct   = 0x473AA0; // M2DE_CVehicle_Construct
        static constexpr std::uintptr_t add_weight  = 0x47D820; // M2DE_CVehicle_AddWeight
    };

    // C_SaveLoadManager helpers used by OnSavePart.
    struct save_load_functions
    {
        static constexpr std::uintptr_t add_dword = 0x2DCAA0; // M2DE_CSaveLoadManager_AddDword
        static constexpr std::uintptr_t add_float = 0x2DCB40; // M2DE_CSaveLoadManager_AddFloat
    };
}
