#include <m2de/game/player_ref.hpp>

#include "detail/game/globals.hpp"
#include "detail/game/offsets/human.hpp"
#include "detail/game/offsets/player.hpp"
#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    float PlayerRef::health() const noexcept
    {
        if (!address_)
            return 0.0f;

        return detail::memory::try_read_field<float>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::human::current_health).value_or(0.0f);
    }

    float PlayerRef::max_health() const noexcept
    {
        if (!address_)
            return 0.0f;

        const void* self = reinterpret_cast<const void*>(address_);

        // `CHuman_GetHealthMax` special-cases the player factory type: the
        // player's maximum health lives in `g_M2DE_PlayerData`, while every
        // other human stores it in `entity + 0x14C`.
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
                            detail::game::offsets::player_data::max_health))
                    {
                        return *value;
                    }
                }
            }
        }

        return detail::memory::try_read_field<float>(
            self, detail::game::offsets::human::max_health).value_or(0.0f);
    }

    bool PlayerRef::is_alive() const noexcept
    {
        if (!address_)
            return false;

        const auto is_dead = detail::memory::try_read_field<std::uint8_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::human::is_dead);

        return is_dead && *is_dead == 0;
    }
}
