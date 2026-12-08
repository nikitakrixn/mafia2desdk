#include <m2de/systems/entity_system.hpp>

#include "detail/game/bindings/entity.hpp"
#include "detail/game/database/entity_database.hpp"
#include "detail/memory/read.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    EntityRef EntitySystem::from_address(std::uintptr_t address) const noexcept
    {
        if (!detail::memory::is_probably_valid_address(address))
            return {};

        EntityRef entity(address);

        const auto vt = entity.vtable();
        if (!detail::memory::is_probably_valid_address(vt))
            return {};

        if (!detail::game::bindings::entity::table_id_sentinels::is_live(entity.table_id()))
            return {};

        return entity;
    }

    bool EntitySystem::is_valid(EntityRef entity) const noexcept
    {
        return static_cast<bool>(from_address(entity.address()));
    }

    std::uint32_t EntitySystem::estimated_count() const noexcept
    {
        const auto& ctx = detail::runtime::context();
        if (!ctx.attached || ctx.module.base == 0)
            return 0;

        return detail::game::entity_database_view(ctx.module.base).estimated_count();
    }

    std::vector<EntityRef> EntitySystem::snapshot() const
    {
        std::vector<EntityRef> result;

        const auto& ctx = detail::runtime::context();
        if (!ctx.attached || ctx.module.base == 0)
            return result;

        const auto database = detail::game::entity_database_view(ctx.module.base);
        result.reserve(database.estimated_count());

        database.for_each_entity(
            [this, &result](std::uintptr_t address)
            {
                if (const auto entity = from_address(address))
                    result.push_back(entity);
            });

        return result;
    }

    void EntitySystem::for_each_entity(const std::function<void(EntityRef)>& visitor) const
    {
        const auto& ctx = detail::runtime::context();
        if (!ctx.attached || ctx.module.base == 0)
            return;

        detail::game::entity_database_view(ctx.module.base)
            .for_each_entity(
                [this, &visitor](std::uintptr_t address)
                {
                    if (const auto entity = from_address(address))
                        visitor(entity);
                });
    }
}
