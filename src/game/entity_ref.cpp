#include <m2de/game/entity_ref.hpp>

#include <cmath>

#include "detail/game/offsets/entity.hpp"
#include "detail/memory/field.hpp"

namespace
{
    bool is_denormal(float value) noexcept
    {
        return std::fpclassify(value) == FP_SUBNORMAL;
    }
}

namespace m2de
{
    std::uintptr_t EntityRef::vtable() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::entity::vtable).value_or(0);
    }

    std::uint32_t EntityRef::table_id() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::entity::table_id).value_or(0);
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
            detail::game::offsets::entity::flags).value_or(0);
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
            detail::game::offsets::entity::name_hash).value_or(0);
    }

    std::uintptr_t EntityRef::frame_node() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::entity::frame_node);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }

    std::optional<m2de::math::Vec3> EntityRef::position() const noexcept
    {
        const auto frame = frame_node();
        if (!frame)
            return std::nullopt;

        const void* node = reinterpret_cast<const void*>(frame);

        const auto x = detail::memory::try_read_field<float>(
            node, detail::game::offsets::entity_frame::pos_x);
        const auto y = detail::memory::try_read_field<float>(
            node, detail::game::offsets::entity_frame::pos_y);
        const auto z = detail::memory::try_read_field<float>(
            node, detail::game::offsets::entity_frame::pos_z);

        if (!x || !y || !z)
            return std::nullopt;

        const math::Vec3 value { *x, *y, *z };

        if (!value.is_finite())
            return std::nullopt;

        // Some entity types (e.g. ActionPointBase) expose a frame node whose
        // transform is never initialized. Those components decode as denormals
        // such as FLT_TRUE_MIN, which are not usable world coordinates.
        if (is_denormal(value.x) || is_denormal(value.y) || is_denormal(value.z))
            return std::nullopt;

        return value;
    }
}
