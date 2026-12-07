#pragma once

#include <cstdint>

#include <m2de/game/entity_ref.hpp>

namespace m2de
{
    class ActorRef : public EntityRef
    {
    public:
        using EntityRef::EntityRef;

        // Raw owner pointer written by the actor's SetOwner vtable slot.
        // Field at `+0x80`; what the pointer refers to is still unknown, so do
        // not treat it as a vehicle reference or an "is in vehicle" flag.
        std::uintptr_t owner() const noexcept;
    };
}
