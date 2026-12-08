#pragma once

#include <m2de/game/actor_vehicle_ref.hpp>

namespace m2de
{
    // View of C_Car : public C_ActorVehicle (FactoryType::Car 0x12, primary
    // vtable RVA 0x1850030).
    class CarRef : public ActorVehicleRef
    {
    public:
        constexpr CarRef() noexcept = default;
        using ActorVehicleRef::ActorVehicleRef;
        explicit CarRef(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;
    };
}
