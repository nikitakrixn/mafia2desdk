#include <m2de/game/car_ref.hpp>

namespace m2de
{
    CarRef::CarRef(EntityRef entity) noexcept
        : ActorVehicleRef(can_wrap(entity) ? entity.address() : 0)
    {
    }

    bool CarRef::can_wrap(EntityRef entity) noexcept
    {
        return entity.factory_type() == FactoryType::Car;
    }
}
