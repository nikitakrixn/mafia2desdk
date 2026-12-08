#pragma once

#include <cstdint>

#include <m2de/game/object_ref.hpp>
#include <m2de/math/vec3.hpp>

namespace m2de
{
    // View of the known S_BaseSeat fields. In cars the vector commonly points
    // to an S_CarSeat record (0x88 bytes) whose S_BaseSeat base subobject
    // begins at offset 0; these accessors only read those base fields. Raw
    // enum values are returned where the engine enum members have not yet
    // been identified.
    class SeatRef : public ObjectRef
    {
    public:
        using ObjectRef::ObjectRef;

        // Raw I_Human2 pointer stored in the seat record; 0 means no pointer.
        std::uintptr_t human_address() const noexcept;

        math::Vec3 position() const noexcept;
        math::Vec3 dimensions() const noexcept;
        std::uintptr_t frame_address() const noexcept;

        // Raw E_SeatType value.
        std::uint32_t seat_type_raw() const noexcept;

        // The two integer keys used by C_ActorVehicle lookup/lock methods.
        std::uint32_t lookup_key_0() const noexcept;
        std::uint32_t lookup_key_1() const noexcept;

        // Raw E_BaseSeatStatus value.
        std::uint32_t status_raw() const noexcept;
    };
}
