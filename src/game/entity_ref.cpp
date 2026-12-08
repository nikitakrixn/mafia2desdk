#include <m2de/game/entity_ref.hpp>

#include "detail/game/bindings/entity.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    std::uint32_t EntityRef::table_id() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::entity::offsets::table_id).value_or(0);
    }

    std::uint32_t EntityRef::instance_id() const noexcept
    {
        return table_id() >> 8;
    }

    std::uint8_t EntityRef::factory_type_byte() const noexcept
    {
        return static_cast<std::uint8_t>(table_id() & 0xFF);
    }

    std::optional<FactoryType> EntityRef::factory_type() const noexcept
    {
        return factory_type_from_byte(factory_type_byte());
    }

    std::uint32_t EntityRef::flags() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::entity::offsets::flags).value_or(0);
    }

    bool EntityRef::is_active() const noexcept
    {
        return (flags() & flag_active) != 0;
    }

    std::uint64_t EntityRef::name_hash() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint64_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::entity::offsets::name_hash).value_or(0);
    }
}
