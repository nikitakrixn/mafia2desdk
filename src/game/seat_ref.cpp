#include <m2de/game/seat_ref.hpp>

#include "detail/game/offsets/seat.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    std::uintptr_t SeatRef::human_address() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::human);
    }

    math::Vec3 SeatRef::position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::position);
    }

    math::Vec3 SeatRef::dimensions() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::dimensions);
    }

    std::uintptr_t SeatRef::frame_address() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::frame);
    }

    std::uint32_t SeatRef::seat_type_raw() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::seat_type);
    }

    std::uint32_t SeatRef::lookup_key_0() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::lookup_key_0);
    }

    std::uint32_t SeatRef::lookup_key_1() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::lookup_key_1);
    }

    std::uint32_t SeatRef::status_raw() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::status);
    }
}
