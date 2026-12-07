#include <m2de/sdk.hpp>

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

    std::cout << "attached\n";
    std::cout << "module base: 0x" << std::hex << std::uppercase << sdk.base() << std::dec << '\n';

    const auto player = sdk.players().local_player();
    if (!player)
    {
        std::cout << "local player is not available yet\n";
        return 0;
    }

    std::cout << "player: 0x" << std::hex << std::uppercase << player.address() << std::dec << '\n';
    std::cout << "table_id: 0x" << std::hex << std::uppercase << player.table_id() << std::dec << '\n';
    std::cout << "instance_id: " << player.instance_id() << '\n';

    std::cout << "factory_type: ";
    if (const auto type = player.factory_type())
        std::cout << m2de::factory_type_name(*type);
    else
        std::cout << "Unknown";
    std::cout << " (0x" << std::hex << std::uppercase
              << static_cast<int>(player.factory_type_byte()) << std::dec << ")\n";
    std::cout << "health: " << player.health() << " / " << player.max_health() << '\n';
    std::cout << "alive: " << (player.is_alive() ? "yes" : "no") << '\n';

    if (const auto pos = player.position())
    {
        std::cout << std::fixed << std::setprecision(3);
        std::cout << "position: " << pos->x << ", " << pos->y << ", " << pos->z << '\n';
    }
    else
    {
        std::cout << "position: unavailable\n";
    }

    return 0;
}
