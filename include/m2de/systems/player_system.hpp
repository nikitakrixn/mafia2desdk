#pragma once

#include <m2de/game/player_ref.hpp>

namespace m2de
{
    class PlayerSystem
    {
    public:
        PlayerRef local_player() const noexcept;
    };
}
