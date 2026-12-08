#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

#include <m2de/game/seat_ref.hpp>
#include <m2de/game/vehicle_ref.hpp>

namespace m2de
{
    // C_ActorVehicle view. Currently constructed only for FactoryType::Car;
    // other vehicle classes are not assumed to share this layout.
    class ActorVehicleRef : public VehicleRef
    {
    public:
        constexpr ActorVehicleRef() noexcept = default;
        explicit ActorVehicleRef(EntityRef entity) noexcept;

        // Number of S_BaseSeat* entries in the actor-vehicle seat vector.
        std::size_t seat_count() const noexcept;

        // S_BaseSeat view at the vector index, if the index is in range.
        std::optional<SeatRef> seat_at(std::size_t index) const noexcept;
    };
}
