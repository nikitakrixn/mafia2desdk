#pragma once

#include <cstdint>
#include <optional>

#include <m2de/game/entity_ref.hpp>
#include <m2de/math/vec3.hpp>

namespace m2de
{
    // View of C_EntityPos : public C_Entity (sizeof == 0x80).
    // Owns the spatial frame node (`+0x78`). Inherited by C_Actor as well as
    // non-actor spatial entities such as C_TrafficCar, C_TrafficHuman,
    // C_TrafficTrain, C_StaticEntity, and C_DamageZone.
    class EntityPosRef : public EntityRef
    {
    public:
        constexpr EntityPosRef() noexcept = default;
        using EntityRef::EntityRef;
        explicit EntityPosRef(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;

        // C_Frame* stored at `+0x78` (returned by virtual slot 2 GetFrameNode).
        std::uintptr_t frame_node() const noexcept;

        // World position read from the frame-node transform (`+0x64/+0x74/+0x84`).
        // Returns std::nullopt when the frame node is missing or its transform
        // is non-finite / uninitialized (denormal).
        std::optional<math::Vec3> position() const noexcept;
    };
}
