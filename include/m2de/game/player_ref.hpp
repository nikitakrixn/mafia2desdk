#pragma once

#include <m2de/game/actor_ref.hpp>

namespace m2de
{
    class PlayerRef : public ActorRef
    {
    public:
        using ActorRef::ActorRef;

        float health() const noexcept;
        float max_health() const noexcept;
        bool is_alive() const noexcept;
    };
}
