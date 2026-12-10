#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/seat/base_seat.hpp"

// DE S_CarSeat : public S_BaseSeat binding (sizeof == 0x88, vtable RVA 0x18E8458).
namespace m2de::detail::game::bindings::seat::car_seat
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
