#pragma once

#include <cstdint>
#include <optional>

#include <m2de/game/object_ref.hpp>
#include <m2de/math/vec3.hpp>

namespace m2de
{
    // S_BaseSeat::E_SeatType (+0x30).
    // M2DE_CCar_InitSeats assigns 1 to seat index 0 and 0 to every other seat;
    // M2DE_CActorVehicle_AddSeat checks for != 1 when creating non-driver
    // seat action ops.
    enum class SeatType : std::uint32_t
    {
        Passenger = 0,
        Driver = 1,
    };

    // S_BaseSeat::E_BaseSeatStatus (+0x40).
    // Driven by the C_Human2CarWrapper state machine (ReserveSeat -> 1,
    // GetIn -> 2, StartDrive / ChangeSeat -> 3, EndDrive -> 4,
    // GetOut / UnreserveSeat -> 0) and dispatched by M2DE_CCar_SetSeatStatus.
    enum class SeatStatus : std::uint32_t
    {
        Empty = 0,
        Reserved = 1,
        Entering = 2,
        Occupied = 3,
        Leaving = 4,
    };

    // View of the confirmed S_BaseSeat fields, plus the confirmed S_CarSeat
    // tail when the seat's primary vtable matches M2DE_VT_S_CarSeat
    // (RVA 0x18E8458).
    class SeatRef : public ObjectRef
    {
    public:
        using ObjectRef::ObjectRef;

        // Primary vtable RVA relative to the attached game module, or 0 if
        // unreadable or outside the main module image.
        std::uintptr_t vtable_rva() const noexcept;

        // True when the seat record's vtable RVA is M2DE_VT_S_CarSeat
        // (0x18E8458, sizeof 0x88).
        bool is_car_seat() const noexcept;

        // Raw I_Human2 pointer stored in the seat record; 0 means no occupant.
        std::uintptr_t human_address() const noexcept;

        math::Vec3 position() const noexcept;
        math::Vec3 dimensions() const noexcept;
        std::uintptr_t frame_address() const noexcept;

        // Raw and typed E_SeatType value (+0x30).
        std::uint32_t seat_type_raw() const noexcept;
        std::optional<SeatType> seat_type() const noexcept;
        bool is_driver_seat() const noexcept;

        // The two integer keys used by C_ActorVehicle lookup/lock methods.
        std::uint32_t lookup_key_0() const noexcept;
        std::uint32_t lookup_key_1() const noexcept;

        // Raw and typed E_BaseSeatStatus value (+0x40).
        std::uint32_t status_raw() const noexcept;
        std::optional<SeatStatus> status() const noexcept;
        bool is_occupied() const noexcept;

        // S_CarSeat tail accessors (+0x48..+0x84). Return std::nullopt unless
        // is_car_seat() is true.
        std::optional<std::uint32_t> car_flags() const noexcept;
        std::optional<std::int32_t> car_door_index() const noexcept;
        std::optional<float> car_weight_mass() const noexcept;
        std::optional<math::Vec3> car_weight_position() const noexcept;
        std::optional<math::Vec3> car_target_aim_position() const noexcept;
        std::optional<math::Vec3> car_target_seat_position() const noexcept;
        std::optional<math::Vec3> car_lock_position() const noexcept;
    };
}
