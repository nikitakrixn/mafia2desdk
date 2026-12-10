#include <m2de/game/seat_ref.hpp>

#include "detail/game/bindings/seat/car_seat.hpp"
#include "detail/memory/read.hpp"

namespace m2de
{
    bool SeatRef::is_car_seat() const noexcept
    {
        return vtable_rva() == detail::game::bindings::seat::car_seat::vtable_rva;
    }

    std::optional<CarSeatRef> SeatRef::as_car_seat() const noexcept
    {
        if (!is_car_seat())
            return std::nullopt;

        return CarSeatRef(address_);
    }

    std::uintptr_t SeatRef::human_address() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::human).value_or(0);
    }

    math::Vec3 SeatRef::position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::position).value_or(math::Vec3 {});
    }

    math::Vec3 SeatRef::dimensions() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::dimensions).value_or(math::Vec3 {});
    }

    std::uintptr_t SeatRef::frame_address() const noexcept
    {
        if (!address_)
            return 0;

        const auto value = detail::memory::try_read_field<std::uintptr_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::frame);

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
            detail::game::bindings::seat::base_seat::offsets::seat_type).value_or(0);
    }

    std::optional<SeatType> SeatRef::seat_type() const noexcept
    {
        if (!address_)
            return std::nullopt;

        const auto raw = detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::seat_type);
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
            detail::game::bindings::seat::base_seat::offsets::lookup_key_0).value_or(0);
    }

    std::uint32_t SeatRef::lookup_key_1() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::lookup_key_1).value_or(0);
    }

    std::uint32_t SeatRef::status_raw() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::status).value_or(0);
    }

    std::optional<SeatStatus> SeatRef::status() const noexcept
    {
        if (!address_)
            return std::nullopt;

        const auto raw = detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::base_seat::offsets::status);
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

    bool SeatRef::is_empty() const noexcept
    {
        return status() == SeatStatus::Empty;
    }

    bool SeatRef::is_reserved() const noexcept
    {
        return status() == SeatStatus::Reserved;
    }

    bool SeatRef::is_entering() const noexcept
    {
        return status() == SeatStatus::Entering;
    }

    bool SeatRef::is_occupied() const noexcept
    {
        return human_address() != 0 && status() == SeatStatus::Occupied;
    }

    bool SeatRef::is_leaving() const noexcept
    {
        return status() == SeatStatus::Leaving;
    }

    CarSeatRef::CarSeatRef(SeatRef seat) noexcept
        : SeatRef(seat.is_car_seat() ? seat.address() : 0)
    {
    }

    std::uint32_t CarSeatRef::flags() const noexcept
    {
        if (!address_)
            return 0;

        return detail::memory::try_read_field<std::uint32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::flags).value_or(0);
    }

    bool CarSeatRef::has_registered_weight() const noexcept
    {
        return (flags()
                & detail::game::bindings::seat::car_seat::flag_bits::weight_registered)
            != 0;
    }

    bool CarSeatRef::has_target_aim() const noexcept
    {
        return (flags()
                & detail::game::bindings::seat::car_seat::flag_bits::has_target_aim)
            != 0;
    }

    bool CarSeatRef::has_target_seat() const noexcept
    {
        return (flags()
                & detail::game::bindings::seat::car_seat::flag_bits::has_target_seat)
            != 0;
    }

    bool CarSeatRef::has_lock_point() const noexcept
    {
        return (flags()
                & detail::game::bindings::seat::car_seat::flag_bits::has_lock_point)
            != 0;
    }

    std::int32_t CarSeatRef::door_index() const noexcept
    {
        if (!address_)
            return -1;

        return detail::memory::try_read_field<std::int32_t>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::door_index).value_or(-1);
    }

    float CarSeatRef::weight_mass() const noexcept
    {
        if (!address_)
            return 0.0f;

        return detail::memory::try_read_field<float>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::weight_mass).value_or(0.0f);
    }

    math::Vec3 CarSeatRef::weight_position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::weight_pos).value_or(math::Vec3 {});
    }

    math::Vec3 CarSeatRef::target_aim_position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::target_aim_pos).value_or(math::Vec3 {});
    }

    math::Vec3 CarSeatRef::target_seat_position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::target_seat_pos).value_or(math::Vec3 {});
    }

    math::Vec3 CarSeatRef::lock_position() const noexcept
    {
        if (!address_)
            return {};

        return detail::memory::try_read_field<math::Vec3>(
            reinterpret_cast<const void*>(address_),
            detail::game::bindings::seat::car_seat::offsets::lock_pos).value_or(math::Vec3 {});
    }
}
