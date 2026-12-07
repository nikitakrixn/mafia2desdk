#pragma once

#include <cstdint>

#include "detail/memory/global.hpp"

namespace m2de::detail::game::raw
{
    struct GameManager;
    struct EntityDatabase;
    struct PlayerData;
}

namespace m2de::detail::game::globals
{
    inline constexpr std::uintptr_t minimum_required_image_size = 0x01CB0000;

    // `*(module_base + 0x1CAF770) -> C_Game*` — single indirection.
    // From IDA: `mov rax, cs:g_CGame; mov r9, [rax+180h]`.
    inline constexpr memory::Global<raw::GameManager, memory::Indirection::Single>
        game_manager { 0x1CAF770 };

    // `*(module_base + 0x1CAF788) -> C_EntityDatabase*` — single indirection.
    // vtable `0x14186F360` (M2DE_VT_WorldEntityManager). Constructor `0x1403D1490`.
    inline constexpr memory::Global<raw::EntityDatabase, memory::Indirection::Single>
        entity_database { 0x1CAF788 };

    // `&g_M2DE_PlayerData` — static player-stat struct at `0x141CA1B38`.
    // From IDA: `M2DE_Player_GetInstance` returns this address directly.
    inline constexpr memory::Global<raw::PlayerData, memory::Indirection::Direct>
        player_data { 0x1CA1B38 };
}
