#pragma once

#include <cstddef>
#include <cstdint>

// DE ai::hear::C_CarEar binding (0x20 bytes, vtable RVA 0x184FE68).
// Embedded in C_Car at car::offsets::car_ear; created by M2DE_CCar_Construct and
// destroyed by M2DE_CCar_DestructorCore through vtable slot 0.
namespace m2de::detail::game::bindings::ai::hear::car_ear
{
    inline constexpr std::size_t class_size = 0x20;
    inline constexpr std::uintptr_t vtable_rva = 0x184FE68; // M2DE_VT_CCarEar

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
}
