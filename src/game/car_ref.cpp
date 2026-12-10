#include <m2de/game/car_ref.hpp>

#include "detail/game/bindings/car/car.hpp"
#include "detail/memory/read.hpp"

namespace m2de
{
    CarRef::CarRef(EntityRef entity) noexcept
        : ActorVehicleRef(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool CarRef::can_wrap(EntityRef entity) noexcept
    {
        return entity.factory_type() == FactoryType::Car;
    }

    std::uintptr_t CarRef::vehicle_address() const noexcept
    {
        if (!address_)
            return 0;

        return address_
            + static_cast<std::uintptr_t>(
                detail::game::bindings::car::offsets::vehicle_subobject);
    }

    std::uintptr_t CarRef::ai_controller_address() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::car::offsets::ai_controller);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }

    std::uintptr_t CarRef::car_ear_address() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::car::offsets::car_ear);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }

    std::size_t CarRef::door_count() const noexcept
    {
        if (!address_)
            return 0;

        const void* self = reinterpret_cast<const void*>(address_);
        const auto begin = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::bindings::car::offsets::door_begin);
        const auto end = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::bindings::car::offsets::door_end);
        const auto capacity = detail::memory::try_read_field<std::uintptr_t>(
            self, detail::game::bindings::car::offsets::door_capacity);

        if (!begin || !end || !capacity)
            return 0;

        if (*begin == 0 || *end < *begin || *capacity < *end)
            return 0;

        constexpr auto entry = detail::game::bindings::car::door_entry_size;
        const auto bytes = *end - *begin;
        if ((bytes % entry) != 0 || ((*capacity - *begin) % entry) != 0)
            return 0;

        return static_cast<std::size_t>(bytes / entry);
    }

    std::optional<std::uint32_t> CarRef::door_index_at(std::size_t index) const noexcept
    {
        if (index >= door_count())
            return std::nullopt;

        const auto begin = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::car::offsets::door_begin);
        if (!begin)
            return std::nullopt;

        const auto entry = *begin
            + index * detail::game::bindings::car::door_entry_size;
        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(entry),
            detail::game::bindings::car::door_entry_offsets::index);
    }
}
