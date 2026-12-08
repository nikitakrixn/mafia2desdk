#include <m2de/game/actor_vehicle_ref.hpp>

#include "detail/game/offsets/actor_vehicle.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    ActorVehicleRef::ActorVehicleRef(EntityRef entity) noexcept
        : VehicleRef(
            entity.factory_type() == FactoryType::Car
                ? entity.address()
                : 0)
    {
    }

    std::size_t ActorVehicleRef::seat_count() const noexcept
    {
        if (!address_)
            return 0;

        const void* self = reinterpret_cast<const void*>(address_);
        const auto begin = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::offsets::actor_vehicle::seats_begin);
        const auto end = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::offsets::actor_vehicle::seats_end);
        const auto capacity = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::offsets::actor_vehicle::seats_capacity);

        if (!begin || !end || !capacity)
            return 0;

        if (*begin == 0 || *end < *begin || *capacity < *end)
            return 0;

        const auto bytes = *end - *begin;
        if ((bytes % sizeof(std::uintptr_t)) != 0
            || ((*capacity - *begin) % sizeof(std::uintptr_t)) != 0)
            return 0;

        return static_cast<std::size_t>(bytes / sizeof(std::uintptr_t));
    }

    std::optional<SeatRef> ActorVehicleRef::seat_at(std::size_t index) const noexcept
    {
        const auto count = seat_count();
        if (index >= count)
            return std::nullopt;

        const void* self = reinterpret_cast<const void*>(address_);
        const auto begin = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::offsets::actor_vehicle::seats_begin);
        if (!begin)
            return std::nullopt;

        const auto entry = *begin + index * sizeof(std::uintptr_t);
        const auto seat = detail::memory::try_read<std::uintptr_t>(entry);

        if (!seat || !detail::memory::is_probably_valid_address(*seat))
            return std::nullopt;

        return SeatRef(*seat);
    }
}
