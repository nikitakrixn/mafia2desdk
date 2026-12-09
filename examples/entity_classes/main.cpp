#include <m2de/sdk.hpp>

#include <iostream>

namespace
{
    void print_class(m2de::EntityRef entity)
    {
        const char* name = "Entity";

        // Most-derived confirmed wrapper first; each `as<T>()` validates the
        // engine type before returning a value.
        if (entity.as<m2de::CarRef>())
            name = "Car";
        else if (entity.as<m2de::ActorVehicleRef>())
            name = "ActorVehicle";
        else if (entity.as<m2de::PlayerRef>())
            name = "Player";
        else if (entity.as<m2de::Human2Ref>())
            name = "Human2";
        else if (entity.as<m2de::ActorRef>())
            name = "Actor";
        else if (entity.as<m2de::EntityPosRef>())
            name = "EntityPos";

        std::cout << "0x" << std::hex << std::uppercase << entity.address()
                  << " table_id=0x" << entity.table_id()
                  << std::dec << " class=" << name;

        if (const auto spatial = entity.as<m2de::EntityPosRef>())
        {
            if (const auto pos = spatial->position())
                std::cout << " pos=(" << pos->x << ", " << pos->y << ", " << pos->z << ')';
        }

        if (const auto human = entity.as<m2de::Human2Ref>())
        {
            std::cout << " health=" << human->health() << '/' << human->max_health()
                      << " alive=" << (human->is_alive() ? 1 : 0);
        }

        std::cout << '\n';
    }
}

int main()
{
    m2de::Sdk sdk;
    const auto attached = sdk.attach();
    if (!attached)
    {
        std::cerr << "attach failed: " << attached.message() << '\n';
        return 1;
    }

    std::size_t actors = 0;
    std::size_t humans = 0;
    std::size_t vehicles = 0;

    sdk.entities().for_each(
        [&](m2de::EntityRef entity)
        {
            if (entity.as<m2de::ActorRef>())
                ++actors;
            if (entity.as<m2de::Human2Ref>())
                ++humans;
            if (entity.as<m2de::ActorVehicleRef>())
                ++vehicles;

            print_class(entity);
        });

    std::cout << "actors: " << actors << ", humans: " << humans
              << ", vehicles: " << vehicles << '\n';
    return 0;
}
