#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

#include <m2de/game/actor_ref.hpp>
#include <m2de/game/seat_ref.hpp>

namespace m2de
{
    // View of C_ActorVehicle : public C_Actor (base extent == 0xE0).
    class ActorVehicleRef : public ActorRef
    {
    public:
        constexpr ActorVehicleRef() noexcept = default;
        using ActorRef::ActorRef;
        explicit ActorVehicleRef(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;

        // Number of S_BaseSeat* entries in the seat vector (`+0xB0/+0xB8/+0xC0`).
        std::size_t seat_count() const noexcept;

        // Base seat view at the vector index, if in range.
        std::optional<SeatRef> seat_at(std::size_t index) const noexcept;

        // Derived S_CarSeat view at the vector index, if in range and backed by
        // M2DE_VT_S_CarSeat.
        std::optional<CarSeatRef> car_seat_at(std::size_t index) const noexcept;
    };
}
