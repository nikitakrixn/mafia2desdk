#pragma once

#include <cstddef>

// Player-stat layout grounded in the DE binary.
//
// `g_M2DE_PlayerData` is a static struct at RVA 0x1CA1B38. The engine's
// `CHuman_GetHealthMax` special-cases the player factory type and reads the
// maximum health from here instead of `entity + 0x14C`.
namespace m2de::detail::game::offsets::player_data
{
    inline constexpr std::ptrdiff_t max_health = 0x00;
}
