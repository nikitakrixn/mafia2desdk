#pragma once

#include <cstddef>

// DE seat record layout. The same fields are present in the base seat record
// and in records created by derived seat constructors.
namespace m2de::detail::game::offsets::seat
{
    inline constexpr std::ptrdiff_t human = 0x08;
    inline constexpr std::ptrdiff_t position = 0x10;
    inline constexpr std::ptrdiff_t dimensions = 0x1C;
    inline constexpr std::ptrdiff_t frame = 0x28;
    inline constexpr std::ptrdiff_t seat_type = 0x30;
    inline constexpr std::ptrdiff_t lookup_key_0 = 0x34;
    inline constexpr std::ptrdiff_t lookup_key_1 = 0x38;

    // E_BaseSeatStatus. The seat vtable's status getter/setter access this
    // field, and the actor-vehicle status methods dispatch through them.
    inline constexpr std::ptrdiff_t status = 0x40;

    // sizeof(S_BaseSeat). The full constructor zeroes through +0x43.
    inline constexpr std::size_t base_size = 0x44;

    // sizeof(S_CarSeat). Car construction paths allocate 0x88 bytes and write
    // the S_CarSeat vtable.
    inline constexpr std::size_t car_size = 0x88;

    // S_CarSeat tail. The flags are a confirmed bitfield; the index starts at
    // -1 and is later set to the index of a matching entry. The address of the
    // tail object is registered with a C_Car-side helper, but its type and the
    // meanings of its transform-like fields are not resolved.
    inline constexpr std::ptrdiff_t car_flags = 0x48;
    inline constexpr std::ptrdiff_t car_match_index = 0x4C;
    inline constexpr std::ptrdiff_t car_tail = 0x50;
}
