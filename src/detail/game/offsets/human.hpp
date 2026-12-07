#pragma once

#include <cstddef>

namespace m2de::detail::game::offsets::human
{
    inline constexpr std::ptrdiff_t current_health = 0x148;
    inline constexpr std::ptrdiff_t max_health     = 0x14C;
    inline constexpr std::ptrdiff_t is_dead        = 0x161;
}
