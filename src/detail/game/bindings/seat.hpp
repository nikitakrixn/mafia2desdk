#pragma once

#include <cstddef>
#include <cstdint>

// DE S_BaseSeat (sizeof == 0x44, vtable RVA 0x18CFE38) and
// S_CarSeat : public S_BaseSeat (sizeof == 0x88, vtable RVA 0x18E8458) bindings.
namespace m2de::detail::game::bindings::seat
{
    namespace base_seat
    {
        inline constexpr std::size_t class_size = 0x44;
        inline constexpr std::uintptr_t vtable_rva = 0x18CFE38; // M2DE_VT_S_BaseSeat (3 slots)

        struct offsets
        {
            static constexpr std::ptrdiff_t vtable       = 0x00;
            static constexpr std::ptrdiff_t human        = 0x08;
            static constexpr std::ptrdiff_t position     = 0x10;
            static constexpr std::ptrdiff_t dimensions   = 0x1C;
            static constexpr std::ptrdiff_t frame        = 0x28;
            static constexpr std::ptrdiff_t seat_type    = 0x30;
            static constexpr std::ptrdiff_t lookup_key_0 = 0x34;
            static constexpr std::ptrdiff_t lookup_key_1 = 0x38;
            static constexpr std::ptrdiff_t reserved_3c  = 0x3C;
            static constexpr std::ptrdiff_t status       = 0x40;
        };

        struct vtable_slots
        {
            static constexpr std::size_t deleting_dtor = 0;
            static constexpr std::size_t get_status    = 1;
            static constexpr std::size_t set_status    = 2;
        };

        struct functions
        {
            static constexpr std::uintptr_t construct_default    = 0xC13CA0; // M2DE_S_BaseSeat_ConstructDefault
            static constexpr std::uintptr_t construct            = 0xC13C40; // M2DE_S_BaseSeat_Construct
            static constexpr std::uintptr_t scalar_deleting_dtor = 0xC1C2A0; // M2DE_S_BaseSeat_ScalarDeletingDestructor
            static constexpr std::uintptr_t get_status           = 0xC3A0B0; // M2DE_S_BaseSeat_GetStatus
            static constexpr std::uintptr_t set_status           = 0xC546D0; // M2DE_S_BaseSeat_SetStatus
        };
    }

    namespace car_seat
    {
        inline constexpr std::size_t class_size = 0x88;
        inline constexpr std::uintptr_t vtable_rva = 0x18E8458; // M2DE_VT_S_CarSeat (3 slots)

        struct offsets : base_seat::offsets
        {
            static constexpr std::ptrdiff_t flags           = 0x48;
            static constexpr std::ptrdiff_t door_index      = 0x4C;
            static constexpr std::ptrdiff_t weight_mass     = 0x50;
            static constexpr std::ptrdiff_t weight_pos      = 0x54;
            static constexpr std::ptrdiff_t target_aim_pos  = 0x60;
            static constexpr std::ptrdiff_t target_seat_pos = 0x6C;
            static constexpr std::ptrdiff_t lock_pos        = 0x78;
        };

        // Bitfield at offsets::flags, set by M2DE_CCar_InitSeats.
        struct flag_bits
        {
            static constexpr std::uint32_t frame_flag        = 0x01;
            static constexpr std::uint32_t driver_seat       = 0x02;
            static constexpr std::uint32_t negative_x        = 0x04;
            static constexpr std::uint32_t weight_registered = 0x08;
            static constexpr std::uint32_t has_target_aim    = 0x10;
            static constexpr std::uint32_t has_target_seat   = 0x20;
            static constexpr std::uint32_t has_lock_point    = 0x40;
        };

        struct vtable_slots : base_seat::vtable_slots
        {
        };

        struct functions : base_seat::functions
        {
            static constexpr std::uintptr_t construct            = 0xDF3A40; // M2DE_S_CarSeat_Construct
            static constexpr std::uintptr_t scalar_deleting_dtor = 0xDF9420; // M2DE_S_CarSeat_ScalarDeletingDestructor
        };
    }
}
