#pragma once

#include <m2de/game/actor_ref.hpp>

namespace m2de
{
    // View of C_Human2 : public I_Human2 : public C_Actor (sizeof == 0x318).
    // Wraps both NPC humans (FactoryType::Human, 0x0E) and the player
    // (FactoryType::Player, 0x10), which inherits C_Human2.
    class Human2Ref : public ActorRef
    {
    public:
        constexpr Human2Ref() noexcept = default;
        using ActorRef::ActorRef;
        explicit Human2Ref(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;

        // Current health (`+0x148`, M2DE_CHuman_GetHealth).
        float health() const noexcept;

        // Maximum health (`+0x14C` for NPC humans, `g_M2DE_PlayerData + 0x00`
        // for the player, matching M2DE_CHuman_GetHealthMax).
        float max_health() const noexcept;

        // Death flag (`+0x161`, M2DE_CHuman_IsDead).
        bool is_dead() const noexcept;
        bool is_alive() const noexcept;
    };
}
