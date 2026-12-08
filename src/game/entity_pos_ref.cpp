#include <m2de/game/entity_pos_ref.hpp>

#include <cmath>

#include "detail/game/bindings/actor.hpp"
#include "detail/game/bindings/entity_pos.hpp"
#include "detail/memory/call.hpp"
#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace
{
    bool is_denormal(float value) noexcept
    {
        return std::fpclassify(value) == FP_SUBNORMAL;
    }
}

namespace m2de
{
    EntityPosRef::EntityPosRef(EntityRef entity) noexcept
        : EntityRef(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool EntityPosRef::can_wrap(EntityRef entity) noexcept
    {
        if (!entity.valid())
            return false;

        // Pure C_Entity instances use M2DE_CEntity_GetEntityType (RVA 0x0B4290,
        // returning 1). Spatial entities derived from C_EntityPos use either
        // M2DE_CEntityPos_GetEntityType (RVA 0x3AC3C0, returning 3) or
        // M2DE_CActor_GetEntityType (RVA 0x0C2F00, returning 5).
        const auto& ctx = detail::runtime::context();
        if (ctx.attached && ctx.module.base != 0 && ctx.module.size != 0)
        {
            using Fn = void (*)();
            const auto slot1 = detail::memory::resolve_vfunc<Fn>(
                entity.address(),
                detail::game::bindings::entity_pos::vtable_slots::get_entity_type);
            if (!slot1)
                return false;

            const auto slot1_rva = reinterpret_cast<std::uintptr_t>(slot1) - ctx.module.base;
            return slot1_rva == detail::game::bindings::entity_pos::functions::get_entity_type
                || slot1_rva == detail::game::bindings::actor::functions::get_entity_type;
        }

        return entity.vtable() != 0;
    }

    std::uintptr_t EntityPosRef::frame_node() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::entity_pos::offsets::frame_node);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }

    std::optional<math::Vec3> EntityPosRef::position() const noexcept
    {
        const auto frame = frame_node();
        if (!frame)
            return std::nullopt;

        const void* node = reinterpret_cast<const void*>(frame);

        const auto x = detail::memory::try_read_field<float>(
            node, detail::game::bindings::entity_pos::frame_offsets::pos_x);
        const auto y = detail::memory::try_read_field<float>(
            node, detail::game::bindings::entity_pos::frame_offsets::pos_y);
        const auto z = detail::memory::try_read_field<float>(
            node, detail::game::bindings::entity_pos::frame_offsets::pos_z);

        if (!x || !y || !z)
            return std::nullopt;

        const math::Vec3 value { *x, *y, *z };
        if (!value.is_finite())
            return std::nullopt;

        if (is_denormal(value.x) || is_denormal(value.y) || is_denormal(value.z))
            return std::nullopt;

        return value;
    }
}
