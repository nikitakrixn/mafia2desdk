#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/human.hpp"

// DE C_Player2 : public C_Human2 binding
// (sizeof == 0x528, factory 0x10, primary vtable RVA 0x184C060).
namespace m2de::detail::game::bindings::player
{
    inline constexpr std::size_t class_size = 0x528;
    inline constexpr std::uintptr_t vtable_rva = 0x184C060; // M2DE_VT_CPlayer

    struct offsets : human::offsets
    {
    };

    struct vtable_slots : human::vtable_slots
    {
    };

    // Static player-stat struct `g_M2DE_PlayerData` at RVA 0x1CA1B38.
    struct player_data_offsets
    {
        static constexpr std::ptrdiff_t max_health = 0x00;
    };
}
