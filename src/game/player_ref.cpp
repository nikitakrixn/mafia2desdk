#include <m2de/game/player_ref.hpp>

namespace m2de
{
    PlayerRef::PlayerRef(EntityRef entity) noexcept
        : Human2Ref(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool PlayerRef::can_wrap(EntityRef entity) noexcept
    {
        return entity.factory_type() == FactoryType::Player;
    }
}
