#include <m2de/game/actor_ref.hpp>

#include "detail/game/offsets/entity.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    std::uintptr_t ActorRef::owner() const noexcept
    {
        if (!address_)
            return 0;

        const void* self = reinterpret_cast<const void*>(address_);
        const auto value = detail::memory::field<std::uintptr_t>(self, detail::game::offsets::entity::owner);

        return detail::memory::is_probably_valid_address(value) ? value : 0;
    }
}
