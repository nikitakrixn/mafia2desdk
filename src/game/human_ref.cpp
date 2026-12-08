#include <m2de/game/human_ref.hpp>

#include "detail/game/bindings/human.hpp"
#include "detail/game/bindings/player.hpp"
#include "detail/game/globals.hpp"
#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    Human2Ref::Human2Ref(EntityRef entity) noexcept
        : ActorRef(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool Human2Ref::can_wrap(EntityRef entity) noexcept
    {
        const auto type = entity.factory_type();
        return type == FactoryType::Human2 || type == FactoryType::Player;
    }

    float Human2Ref::health() const noexcept
    {
        if (!address_)
            return 0.0f;

        return detail::memory::try_read_field<float>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::human::offsets::current_health).value_or(0.0f);
    }

    float Human2Ref::max_health() const noexcept
    {
        if (!address_)
            return 0.0f;

        const void* self = reinterpret_cast<const void*>(address_);

        // `M2DE_CHuman_GetHealthMax` special-cases factory type 0x10 (Player)
        // and reads maximum health from `g_M2DE_PlayerData + 0x00`, while NPC
        // `C_Human2` instances store maximum health at `entity + 0x14C`.
        if (factory_type() == FactoryType::Player)
        {
            const auto& ctx = detail::runtime::context();
            if (ctx.attached && ctx.module.base != 0)
            {
                const auto* data = detail::game::globals::player_data.get(ctx.module.base);
                if (data)
                {
                    if (const auto value = detail::memory::try_read_field<float>(
                            static_cast<const void*>(data),
                            detail::game::bindings::player::player_data_offsets::max_health))
                    {
                        return *value;
                    }
                }
            }
        }

        return detail::memory::try_read_field<float>(
            self,
            detail::game::bindings::human::offsets::max_health).value_or(0.0f);
    }

    bool Human2Ref::is_dead() const noexcept
    {
        if (!address_)
            return true;

        const auto dead = detail::memory::try_read_field<std::uint8_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::human::offsets::is_dead);

        return !dead || *dead != 0;
    }

    bool Human2Ref::is_alive() const noexcept
    {
        return valid() && !is_dead();
    }
}
