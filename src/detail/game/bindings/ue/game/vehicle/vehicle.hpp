#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/ue/game/crashobject/deformation.hpp"
#include "detail/game/bindings/ue/game/crashobject/save_load_manager.hpp"
#include "detail/game/bindings/ue/sys/physics/rigid_body.hpp"

// DE ue::game::vehicle::C_Vehicle binding. C_Vehicle is embedded in C_Car at
// +0xE0 (see car::offsets::vehicle_subobject); it is not a base of C_Car.
namespace m2de::detail::game::bindings::ue::game::vehicle::vehicle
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

    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor              = 0;
        static constexpr std::size_t on_save_part               = 1;
        static constexpr std::size_t on_save_other              = 2;
        static constexpr std::size_t on_load_part               = 4;
        static constexpr std::size_t on_load_other              = 5;
        static constexpr std::size_t on_after_load              = 6;
        static constexpr std::size_t get_init_data              = 7;
        static constexpr std::size_t hit_energy_filter          = 10;
        static constexpr std::size_t create_part                = 12;
        static constexpr std::size_t delete_part                = 13;
        static constexpr std::size_t deform_change_step1        = 14;
        static constexpr std::size_t deform_change_step2        = 15;
        static constexpr std::size_t joint_break                = 16;
        static constexpr std::size_t deform_part_energy_changed = 17;
        static constexpr std::size_t can_unlink                 = 18;
        static constexpr std::size_t process_joint              = 19;
        static constexpr std::size_t create_new_owner           = 20;
        static constexpr std::size_t init_rigid_body            = 24;
        static constexpr std::size_t init_joint                 = 25;
        static constexpr std::size_t done_rigid_body            = 26;
        static constexpr std::size_t done_joint                 = 27;
        static constexpr std::size_t change_joint               = 28;
        static constexpr std::size_t change_rigid               = 29;
        static constexpr std::size_t update_volumes_mass_com    = 30;
        static constexpr std::size_t remove_volumes             = 31;
        static constexpr std::size_t set_spz_text               = 34;
        static constexpr std::size_t set_vehicle_dirty          = 36;
        static constexpr std::size_t change_rigid_no_ibs        = 49;
        static constexpr std::size_t on_universal_rb_joint_break = 56;
        static constexpr std::size_t on_activated               = 57;
        static constexpr std::size_t on_simulation_step         = 58;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct                  = 0x473AA0; // M2DE_CVehicle_Construct
        static constexpr std::uintptr_t add_weight                 = 0x47D820; // M2DE_CVehicle_AddWeight
        static constexpr std::uintptr_t scalar_deleting_dtor       = 0x47C020; // M2DE_CVehicle_ScalarDeletingDestructor
        static constexpr std::uintptr_t on_save_part               = 0x4AFD70; // M2DE_CVehicle_OnSavePart
        static constexpr std::uintptr_t on_save_other              = 0x4AF980; // M2DE_CVehicle_OnSaveOther
        static constexpr std::uintptr_t on_load_part               = 0x4AF580; // M2DE_CVehicle_OnLoadPart
        static constexpr std::uintptr_t on_load_other              = 0x4AEEF0; // M2DE_CVehicle_OnLoadOther
        static constexpr std::uintptr_t on_after_load              = 0x4AE220; // M2DE_CVehicle_OnAfterLoad
        static constexpr std::uintptr_t get_init_data              = 0x498890; // M2DE_CVehicle_GetInitData
        static constexpr std::uintptr_t hit_energy_filter          = 0x49B500; // M2DE_CVehicle_HitEnergyFilter
        static constexpr std::uintptr_t create_part                = 0x482B70; // M2DE_CVehicle_CreatePart
        static constexpr std::uintptr_t delete_part                = 0x486650; // M2DE_CVehicle_DeletePart
        static constexpr std::uintptr_t deform_change_step1        = 0x4853B0; // M2DE_CVehicle_DeformChangeStep1
        static constexpr std::uintptr_t deform_change_step2        = 0x485DB0; // M2DE_CVehicle_DeformChangeStep2
        static constexpr std::uintptr_t joint_break                = 0x4AA8A0; // M2DE_CVehicle_JointBreak
        static constexpr std::uintptr_t deform_part_energy_changed = 0x486340; // M2DE_CVehicle_DeformPartEnergyChanged
        static constexpr std::uintptr_t can_unlink                 = crashobject::deformation::functions::can_unlink;
        static constexpr std::uintptr_t process_joint              = crashobject::deformation::functions::process_joint;
        static constexpr std::uintptr_t create_new_owner           = 0x482AF0; // M2DE_CVehicle_CreateNewOwner
        static constexpr std::uintptr_t init_rigid_body            = 0x4A56E0; // M2DE_CVehicle_InitRigidBody
        static constexpr std::uintptr_t init_joint                 = 0x4A0870; // M2DE_CVehicle_InitJoint
        static constexpr std::uintptr_t done_rigid_body            = 0x48BB60; // M2DE_CVehicle_DoneRigidBody
        static constexpr std::uintptr_t done_joint                 = 0x48BAE0; // M2DE_CVehicle_DoneJoint
        static constexpr std::uintptr_t change_joint               = 0x47E500; // M2DE_CVehicle_ChangeJoint
        static constexpr std::uintptr_t change_rigid               = 0x47E6C0; // M2DE_CVehicle_ChangeRigid
        static constexpr std::uintptr_t update_volumes_mass_com    = 0x4D69E0; // M2DE_CVehicle_UpdateVolumesMassAndCOM
        static constexpr std::uintptr_t remove_volumes             = 0x4B43A0; // M2DE_CVehicle_RemoveVolumes
        static constexpr std::uintptr_t set_spz_text               = 0x4BF080; // M2DE_CVehicle_SetSPZText
        static constexpr std::uintptr_t set_vehicle_dirty          = 0x4C1DC0; // M2DE_CVehicle_SetVehicleDirty
        static constexpr std::uintptr_t change_rigid_no_ibs        = 0x47E710; // M2DE_CVehicle_ChangeRigidNoIBs
        static constexpr std::uintptr_t on_universal_rb_joint_break = 0x4AA200; // M2DE_CVehicle_OnUniversalRBJointBreak
        static constexpr std::uintptr_t on_activated               = 0x4AA2F0; // M2DE_CVehicle_OnActivated
        static constexpr std::uintptr_t on_simulation_step         = 0x47C6E0; // M2DE_CVehicle_OnSimulationStep
        static constexpr std::uintptr_t close_skidmarks            = 0x47F480; // M2DE_CVehicle_CloseSkidmarks
    };
}
