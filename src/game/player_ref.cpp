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

        const void* self = reinterpret_cast<const void*>(address_);
        return detail::memory::field<float>(self, detail::game::offsets::human::current_health);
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
                    return detail::memory::field<float>(
                        data, detail::game::offsets::player_data::max_health);
                }
            }
        }

        return detail::memory::field<float>(self, detail::game::offsets::human::max_health);
    }

    bool PlayerRef::is_alive() const noexcept
    {
        if (!address_)
            return false;

        const void* self = reinterpret_cast<const void*>(address_);
        return detail::memory::field<std::uint8_t>(self, detail::game::offsets::human::is_dead) == 0;
    }
}
