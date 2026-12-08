#pragma once

#include <cstddef>

namespace m2de::detail::game::offsets::actor_vehicle
{
    inline constexpr std::ptrdiff_t seats_begin = 0xB0;
    inline constexpr std::ptrdiff_t seats_end = 0xB8;
    inline constexpr std::ptrdiff_t seats_capacity = 0xC0;
}
