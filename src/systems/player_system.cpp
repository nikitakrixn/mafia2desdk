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

        const auto slot = detail::memory::try_read_field<std::uintptr_t>(
            static_cast<const void*>(manager),
            detail::game::offsets::game_manager::active_player_slot_0);

        if (!slot || !detail::memory::is_probably_valid_address(*slot))
            return {};

        PlayerRef player(*slot);

        // The active-player slot must point at a `C_Player2`, whose factory
        // type is `0x10` (set by its constructor). Reject any other entity so a
        // stale or repurposed slot cannot be mistaken for the player.
        if (player.vtable() == 0 || player.factory_type() != FactoryType::Player)
            return {};

        return player;
    }
}
