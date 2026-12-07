#pragma once

#include <cstdint>
#include <functional>
#include <vector>

#include <m2de/game/entity_ref.hpp>

namespace m2de
{
    class EntitySystem
    {
    public:
        EntityRef from_address(std::uintptr_t address) const noexcept;
        bool is_valid(EntityRef entity) const noexcept;

        // Number of entities reported by the EntityDatabase
        // (primary table + overflow vector), before per-entity validation.
        std::uint32_t estimated_count() const noexcept;

        // Validated snapshot of the current world entities.
        std::vector<EntityRef> snapshot() const;

        template <typename Fn>
        void for_each(Fn&& fn) const
        {
            for_each_entity([&fn](EntityRef entity) { fn(entity); });
        }

    private:
        void for_each_entity(const std::function<void(EntityRef)>& visitor) const;
    };
}
