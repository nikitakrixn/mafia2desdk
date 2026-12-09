#include <m2de/sdk.hpp>

#include <iostream>

namespace
{
    const char* seat_type_name(std::optional<m2de::SeatType> type)
    {
        if (!type)
            return "Unknown";

        switch (*type)
        {
        case m2de::SeatType::Passenger:
            return "Passenger";
        case m2de::SeatType::Driver:
            return "Driver";
        }

        return "Unknown";
    }

    const char* seat_status_name(std::optional<m2de::SeatStatus> status)
    {
        if (!status)
            return "Unknown";

        switch (*status)
        {
        case m2de::SeatStatus::Empty:
            return "Empty";
        case m2de::SeatStatus::Reserved:
            return "Reserved";
        case m2de::SeatStatus::Entering:
            return "Entering";
        case m2de::SeatStatus::Occupied:
            return "Occupied";
        case m2de::SeatStatus::Leaving:
            return "Leaving";
        }

        return "Unknown";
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

    std::cout << "module base: 0x" << std::hex << std::uppercase << sdk.base() << std::dec << '\n';

    std::size_t cars = 0;
    std::size_t seats_seen = 0;

    sdk.entities().for_each(
        [&](m2de::EntityRef entity)
        {
            const auto car = entity.as<m2de::CarRef>();
            if (!car)
                return;

            ++cars;
            std::cout << "car 0x" << std::hex << std::uppercase << car->address()
                      << " table_id=0x" << car->table_id() << std::dec
                      << " seats=" << car->seat_count()
                      << " doors=" << car->door_count() << '\n';

            for (std::size_t index = 0; index < car->seat_count(); ++index)
            {
                const auto seat = car->seat_at(index);
                if (!seat)
                    continue;

                ++seats_seen;
                std::cout << "  [" << index << "] "
                          << seat_type_name(seat->seat_type())
                          << " status=" << seat_status_name(seat->status())
                          << " keys=(" << seat->lookup_key_0() << ',' << seat->lookup_key_1() << ')';

                if (const auto occupant = seat->human_address())
                    std::cout << " human=0x" << std::hex << std::uppercase << occupant << std::dec;

                if (const auto car_seat = seat->as_car_seat())
                {
                    std::cout << " flags=0x" << std::hex << std::uppercase << car_seat->flags()
                              << std::dec
                              << " door=" << car_seat->door_index()
                              << " mass=" << car_seat->weight_mass();
                }

                std::cout << '\n';
            }
        });

    std::cout << "cars: " << cars << ", seats: " << seats_seen << '\n';
    return 0;
}
