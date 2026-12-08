#include <m2de/sdk.hpp>

#include <cstddef>
#include <iomanip>
#include <iostream>

int main()
{
    m2de::Sdk sdk;

    const auto result = sdk.attach();
    if (!result)
    {
        std::cerr << "attach failed: " << result.message() << '\n';
        return 1;
    }

    const auto entities = sdk.entities();

    std::cout << "estimated entities: " << entities.estimated_count() << '\n';

    const auto snapshot = entities.snapshot();
    std::cout << "valid entities: " << snapshot.size() << '\n';

    constexpr std::size_t max_print = 50;
    for (std::size_t i = 0; i < snapshot.size() && i < max_print; ++i)
    {
        const auto& entity = snapshot[i];
        const auto type = entity.factory_type();

        std::cout << "0x" << std::hex << std::uppercase << entity.address() << std::dec
                  << " table_id=0x" << std::hex << std::uppercase << entity.table_id() << std::dec
                  << " instance=" << entity.instance_id()
                  << " type=";

        if (type)
        {
            std::cout << m2de::factory_type_name(*type);
        }
        else
        {
            std::cout << "Unknown(0x" << std::hex << std::uppercase
                      << static_cast<int>(entity.factory_type_byte()) << std::dec << ')';
        }

        std::cout << " active=" << (entity.is_active() ? 1 : 0);

        if (const auto hash = entity.name_hash())
            std::cout << " name=0x" << std::hex << std::uppercase << hash << std::dec;

        if (const auto spatial = entity.as<m2de::EntityPosRef>())
        {
            if (const auto pos = spatial->position())
                std::cout << " pos=(" << pos->x << ", " << pos->y << ", " << pos->z << ')';
        }

        std::cout << '\n';
    }

    return 0;
}
