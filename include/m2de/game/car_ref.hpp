#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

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

        // Address of the C_Vehicle subobject at `+0xE0`.
        std::uintptr_t vehicle_address() const noexcept;

        // C_AIController* at `+0xF10`, or 0 when absent.
        std::uintptr_t ai_controller_address() const noexcept;

        // ai::hear::C_CarEar* at `+0x11A8`, or 0 when absent.
        std::uintptr_t car_ear_address() const noexcept;

        // Door descriptor vector at `+0x1048/+0x1050` (0x1C-byte entries).
        std::size_t door_count() const noexcept;

        // Door index stored at entry `+0x18`, matching the argument of
        // M2DE_CCar_GetCarDoorHandlePoint.
        std::optional<std::uint32_t> door_index_at(std::size_t index) const noexcept;
    };
}
