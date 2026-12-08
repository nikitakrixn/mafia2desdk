#include <m2de/game/actor_ref.hpp>

#include "detail/game/bindings/actor.hpp"
#include "detail/memory/call.hpp"
#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    ActorRef::ActorRef(EntityRef entity) noexcept
        : EntityPosRef(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool ActorRef::can_wrap(EntityRef entity) noexcept
    {
        if (!entity.valid())
            return false;

        // Every C_Actor (and every class derived from C_Actor) inherits
        // virtual slot 1 GetEntityType = M2DE_CActor_GetEntityType (RVA 0x0C2F00,
        // returning 5).
        const auto& ctx = detail::runtime::context();
        if (ctx.attached && ctx.module.base != 0 && ctx.module.size != 0)
        {
            using Fn = void (*)();
            const auto slot1 = detail::memory::resolve_vfunc<Fn>(
                entity.address(),
                detail::game::bindings::actor::vtable_slots::get_entity_type);
            if (!slot1)
                return false;

            const auto slot1_rva = reinterpret_cast<std::uintptr_t>(slot1) - ctx.module.base;
            return slot1_rva == detail::game::bindings::actor::functions::get_entity_type;
        }

        return entity.vtable() != 0;
    }

    std::uintptr_t ActorRef::owner() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::actor::offsets::owner);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }
}
