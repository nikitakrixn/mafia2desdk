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

    // sizeof(S_BaseSeat). Both constructors initialize through +0x43.
    inline constexpr std::size_t base_size = 0x44;

    // sizeof(S_CarSeat). Car seat construction paths allocate 0x88 bytes and
    // write the S_CarSeat vtable.
    inline constexpr std::size_t car_size = 0x88;

    // S_CarSeat tail initialized by M2DE_CCar_InitSeats (0x140E1A690) and
    // updated by M2DE_CCar_SetSeatMass (0x140E31290):
    // - car_flags (+0x48): bitfield (0x02 driver seat, 0x04 negative X,
    //   0x08 weight registered, 0x10 TARGET AIM, 0x20 TARGET SEAT, 0x40 LOCK)
    // - car_door_index (+0x4C): linked door index, or -1 when none
    // - car_weight_mass (+0x50) + car_weight_pos (+0x54): 16-byte weight entry
    //   registered with M2DE_CVehicle_AddWeight (0x14047D820)
    // - car_target_aim_pos (+0x60), car_target_seat_pos (+0x6C),
    //   car_lock_pos (+0x78): local positions populated from frame properties
    //   or from the car's seat descriptor table
    inline constexpr std::ptrdiff_t car_flags = 0x48;
    inline constexpr std::ptrdiff_t car_door_index = 0x4C;
    inline constexpr std::ptrdiff_t car_weight_mass = 0x50;
    inline constexpr std::ptrdiff_t car_weight_pos = 0x54;
    inline constexpr std::ptrdiff_t car_target_aim_pos = 0x60;
    inline constexpr std::ptrdiff_t car_target_seat_pos = 0x6C;
    inline constexpr std::ptrdiff_t car_lock_pos = 0x78;
}
