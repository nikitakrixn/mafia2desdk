#pragma once

#include <cstdint>
#include <optional>

#include <m2de/game/object_ref.hpp>
#include <m2de/math/vec3.hpp>

namespace m2de
{
    class CarSeatRef;

    // S_BaseSeat::E_SeatType (+0x30).
    enum class SeatType : std::uint32_t
    {
        Passenger = 0,
        Driver = 1,
    };

    // S_BaseSeat::E_BaseSeatStatus (+0x40).
    enum class SeatStatus : std::uint32_t
    {
        Empty = 0,
        Reserved = 1,
        Entering = 2,
        Occupied = 3,
        Leaving = 4,
    };

    // View of S_BaseSeat (sizeof == 0x44, vtable RVA 0x18CFE38).
    class SeatRef : public ObjectRef
    {
    public:
        using ObjectRef::ObjectRef;

        // True when the seat record's primary vtable RVA is M2DE_VT_S_CarSeat
        // (0x18E8458, sizeof == 0x88).
        bool is_car_seat() const noexcept;

        // Checked downcast to S_CarSeat.
        std::optional<CarSeatRef> as_car_seat() const noexcept;

        // Raw I_Human2 pointer stored at `+0x08`; 0 means no occupant.
        std::uintptr_t human_address() const noexcept;

        math::Vec3 position() const noexcept;
        math::Vec3 dimensions() const noexcept;
        std::uintptr_t frame_address() const noexcept;

        // Raw and typed E_SeatType value (`+0x30`).
        std::uint32_t seat_type_raw() const noexcept;
        std::optional<SeatType> seat_type() const noexcept;
        bool is_driver_seat() const noexcept;

        // The two integer keys (`+0x34`, `+0x38`) used by C_ActorVehicle
        // lookup/lock methods.
        std::uint32_t lookup_key_0() const noexcept;
        std::uint32_t lookup_key_1() const noexcept;

        // Raw and typed E_BaseSeatStatus value (`+0x40`).
        std::uint32_t status_raw() const noexcept;
        std::optional<SeatStatus> status() const noexcept;
        bool is_empty() const noexcept;
        bool is_reserved() const noexcept;
        bool is_entering() const noexcept;
        bool is_occupied() const noexcept;
        bool is_leaving() const noexcept;
    };

    // View of S_CarSeat : public S_BaseSeat (sizeof == 0x88, vtable RVA 0x18E8458).
    class CarSeatRef : public SeatRef
    {
    public:
        constexpr CarSeatRef() noexcept = default;
        using SeatRef::SeatRef;
        explicit CarSeatRef(SeatRef seat) noexcept;

        // Bitfield at `+0x48` (see m2de::detail::game::bindings::seat::car_seat::flag_bits).
        std::uint32_t flags() const noexcept;
        bool has_registered_weight() const noexcept;
        bool has_target_aim() const noexcept;
        bool has_target_seat() const noexcept;
        bool has_lock_point() const noexcept;

        // Linked door index at `+0x4C`, or -1 when no door is associated.
        std::int32_t door_index() const noexcept;

        // Passenger weight mass at `+0x50` (0.0f when empty, up to 70.0f via
        // M2DE_CCar_SetSeatMass) and local weight application point at `+0x54`.
        float weight_mass() const noexcept;
        math::Vec3 weight_position() const noexcept;

        // Local positions at `+0x60`, `+0x6C`, `+0x78` initialized from the
        // seat frame's TARGET AIM, TARGET SEAT, and LOCK properties.
        math::Vec3 target_aim_position() const noexcept;
        math::Vec3 target_seat_position() const noexcept;
        math::Vec3 lock_position() const noexcept;
    };
}
