#pragma once

#include <concepts>
#include <cstdint>
#include <optional>

#include <m2de/game/factory_type.hpp>
#include <m2de/game/object_ref.hpp>

namespace m2de
{
    // View of C_Entity (sizeof == 0x78).
    class EntityRef : public ObjectRef
    {
    public:
        using ObjectRef::ObjectRef;

        // C_Entity flag bits, grounded in the DE binary.
        static constexpr std::uint32_t flag_active    = 0x00000001;
        static constexpr std::uint32_t flag_game_init = 0x00000020;

        std::uint32_t table_id() const noexcept;

        // Upper 24 bits of `table_id` (the entity database hashes by `table_id >> 8`).
        std::uint32_t instance_id() const noexcept;

        // Raw low byte of `table_id`.
        std::uint8_t factory_type_byte() const noexcept;

        // Named factory type, or std::nullopt for an unmapped byte.
        std::optional<FactoryType> factory_type() const noexcept;

        // Raw C_Entity flags (`+0x28`).
        std::uint32_t flags() const noexcept;

        // True while the entity is active (`flags & 0x1`).
        bool is_active() const noexcept;

        // 64-bit entity name hash (`+0x30`), 0 for unnamed entities.
        std::uint64_t name_hash() const noexcept;

        // Checked downcast to any derived entity wrapper (ActorRef, Human2Ref,
        // PlayerRef, ActorVehicleRef, CarRef). Each derived wrapper validates
        // the entity in its `explicit Derived(EntityRef)` constructor and resets
        // its address to 0 on mismatch.
        template <typename DerivedRef>
            requires std::derived_from<DerivedRef, EntityRef>
                && std::constructible_from<DerivedRef, EntityRef>
        std::optional<DerivedRef> as() const noexcept
        {
            if (!valid())
                return std::nullopt;

            DerivedRef derived(*this);
            if (!derived.valid())
                return std::nullopt;

            return derived;
        }
    };
}
