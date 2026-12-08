#pragma once

#include <cstdint>

#include <m2de/game/entity_pos_ref.hpp>

namespace m2de
{
    // View of C_Actor : public C_EntityPos (sizeof == 0xA8).
    // Adds the actor owner pointer (`+0x80`) and action vector (`+0x88..+0xA0`).
    class ActorRef : public EntityPosRef
    {
    public:
        constexpr ActorRef() noexcept = default;
        using EntityPosRef::EntityPosRef;
        explicit ActorRef(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;

        // Raw owner pointer at `+0x80` written by virtual slot 45 SetOwner.
        std::uintptr_t owner() const noexcept;
    };
}
