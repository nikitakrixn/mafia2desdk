#pragma once

#include <m2de/game/actor_ref.hpp>

namespace m2de
{
    // Typed marker for vehicles. Concrete class identity comes from
    // EntityRef::factory_type(); this class deliberately assumes no behavior.
    class VehicleRef : public ActorRef
    {
    public:
        using ActorRef::ActorRef;
    };
}
