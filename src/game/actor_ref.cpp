#include <m2de/game/actor_ref.hpp>

#include "detail/game/offsets/entity.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    std::uintptr_t ActorRef::owner() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::entity::owner);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }
}
