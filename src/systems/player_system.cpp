#include <m2de/systems/player_system.hpp>

#include "detail/game/globals.hpp"
#include "detail/game/offsets/game_manager.hpp"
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

        const auto player_ptr = reinterpret_cast<std::uintptr_t>(
            detail::memory::field<void*>(manager, detail::game::offsets::game_manager::active_player_slot_0));

        if (!detail::memory::is_probably_valid_address(player_ptr))
            return {};

        PlayerRef player(player_ptr);

        if (player.vtable() == 0)
            return {};

        return player;
    }
}
