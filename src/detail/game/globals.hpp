#pragma once

#include <cstdint>

#include "detail/memory/global.hpp"

namespace m2de::detail::game::raw
{
    struct GameManager;
    struct EntityList;
    struct PlayerData;
}

namespace m2de::detail::game::globals
{
    // `*(module_base + 0x1CAF770) -> C_Game*` — single indirection.
    // From IDA: `mov rax, cs:g_C_Game; mov r9, [rax+180h]`.
    inline constexpr memory::Global<raw::GameManager, memory::Indirection::Single>
        game_manager { 0x1CAF770 };

    // `*(module_base + 0x1CAF788) -> C_EntityList*` — single indirection.
    // vtable `0x14186F360` (M2DE_VT_C_EntityList). Constructor `0x1403D1490`.
    inline constexpr memory::Global<raw::EntityList, memory::Indirection::Single>
        entity_list { 0x1CAF788 };

    // `&g_M2DE_PlayerData` — static player-stat struct at `0x141CA1B38`.
    // From IDA: `M2DE_Player_GetInstance` returns this address directly.
    inline constexpr memory::Global<raw::PlayerData, memory::Indirection::Direct>
        player_data { 0x1CA1B38 };
}
