#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::game::vehicle::C_Vehicle binding. C_Vehicle is embedded in C_Car at
// +0xE0 (see car::offsets::vehicle_subobject); it is not a base of C_Car.
namespace m2de::detail::game::bindings::vehicle
{
    // Generic C_Vehicle primary vtable written by M2DE_CVehicle_Construct.
    inline constexpr std::uintptr_t vtable_rva = 0x1874140; // M2DE_VT_CVehicle

    // C_Car-specific C_Vehicle subobject vtable installed afterwards by
    // M2DE_CCar_Construct (overrides). Its slot 0 is an adjustor thunk to
    // C_Car::~C_Car.
    inline constexpr std::uintptr_t car_subobject_vtable_rva = 0x1850298; // M2DE_VT_CCar_Vehicle_PhThingDeform

    struct offsets
    {
        // Secondary vtable pointers written by M2DE_CVehicle_Construct,
        // relative to the C_Vehicle subobject.
        static constexpr std::ptrdiff_t physics_contact_vtable    = 0x100;
        static constexpr std::ptrdiff_t simulation_callback_vtable = 0x108;
        static constexpr std::ptrdiff_t joint_break_vtable         = 0x118;
        static constexpr std::ptrdiff_t activated_vtable           = 0x130;
    };

    // Confirmed slots of the C_Vehicle primary vtable.
    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor = 0;
        static constexpr std::size_t on_save_part  = 1;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct    = 0x473AA0; // M2DE_CVehicle_Construct
        static constexpr std::uintptr_t add_weight   = 0x47D820; // M2DE_CVehicle_AddWeight
        static constexpr std::uintptr_t on_save_part = 0x4AFD70; // M2DE_CVehicle_OnSavePart
    };

    // C_SaveLoadManager helpers used by OnSavePart.
    struct save_load_functions
    {
        static constexpr std::uintptr_t add_dword = 0x2DCAA0; // M2DE_CSaveLoadManager_AddDword
        static constexpr std::uintptr_t add_float = 0x2DCB40; // M2DE_CSaveLoadManager_AddFloat
    };
}
