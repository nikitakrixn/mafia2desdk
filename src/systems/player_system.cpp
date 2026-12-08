#include <m2de/systems/player_system.hpp>

#include "detail/game/bindings/game_manager.hpp"
#include "detail/game/globals.hpp"
#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    PlayerRef PlayerSystem::local_player() const noexcept
    {
        const auto& ctx = detail::runtime::context();
        if (!ctx.attached || ctx.module.base == 0)
            return {};

        auto* manager = detail::game::globals::game_manager.get(ctx.module.base);
        if (!manager)
            return {};

        const auto slot = detail::memory::try_read_field<std::uintptr_t>(
            static_cast<const void*>(manager),
            detail::game::bindings::game_manager::offsets::active_player_slot_0);

        if (!slot || !detail::memory::is_probably_valid_address(*slot))
            return {};

        PlayerRef player { EntityRef(*slot) };
        if (!player.valid() || player.vtable() == 0)
            return {};

        return player;
    }
}
