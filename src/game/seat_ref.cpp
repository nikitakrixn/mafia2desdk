#include <m2de/game/seat_ref.hpp>

#include "detail/game/offsets/seat.hpp"
#include "detail/memory/field.hpp"

namespace m2de
{
    std::uintptr_t SeatRef::human_address() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::human).value_or(0);
    }

    math::Vec3 SeatRef::position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::position).value_or(math::Vec3 {});
    }

    math::Vec3 SeatRef::dimensions() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::dimensions).value_or(math::Vec3 {});
    }

    std::uintptr_t SeatRef::frame_address() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::frame);

        if (!value || !detail::memory::is_probably_valid_address(*value))
            return 0;

        return *value;
    }

    std::uint32_t SeatRef::seat_type_raw() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::seat_type).value_or(0);
    }

    std::optional<SeatType> SeatRef::seat_type() const noexcept
    {
        if (!address_)
            return std::nullopt;

        const auto raw = detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::seat_type);
        if (!raw)
            return std::nullopt;

        switch (*raw)
        {
        case static_cast<std::uint32_t>(SeatType::Passenger):
            return SeatType::Passenger;
        case static_cast<std::uint32_t>(SeatType::Driver):
            return SeatType::Driver;
        default:
            return std::nullopt;
        }
    }

    bool SeatRef::is_driver_seat() const noexcept
    {
        return seat_type() == SeatType::Driver;
    }

    std::uint32_t SeatRef::lookup_key_0() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::lookup_key_0).value_or(0);
    }

    std::uint32_t SeatRef::lookup_key_1() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::lookup_key_1).value_or(0);
    }

    std::uint32_t SeatRef::status_raw() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::status).value_or(0);
    }

    std::optional<SeatStatus> SeatRef::status() const noexcept
    {
        if (!address_)
            return std::nullopt;

        const auto raw = detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::offsets::seat::status);
        if (!raw)
            return std::nullopt;

        switch (*raw)
        {
        case static_cast<std::uint32_t>(SeatStatus::Empty):
            return SeatStatus::Empty;
        case static_cast<std::uint32_t>(SeatStatus::Reserved):
            return SeatStatus::Reserved;
        case static_cast<std::uint32_t>(SeatStatus::Entering):
            return SeatStatus::Entering;
        case static_cast<std::uint32_t>(SeatStatus::Occupied):
            return SeatStatus::Occupied;
        case static_cast<std::uint32_t>(SeatStatus::Leaving):
            return SeatStatus::Leaving;
        default:
            return std::nullopt;
        }
    }

    bool SeatRef::is_occupied() const noexcept
    {
        return human_address() != 0 && status() == SeatStatus::Occupied;
    }
}
