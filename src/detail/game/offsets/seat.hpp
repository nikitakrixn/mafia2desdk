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
}
