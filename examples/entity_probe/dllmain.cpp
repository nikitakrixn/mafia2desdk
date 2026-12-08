#include <Windows.h>

#include <m2de/sdk.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
    const char* seat_type_name(std::optional<m2de::SeatType> type) noexcept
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

    const char* seat_status_name(std::optional<m2de::SeatStatus> status) noexcept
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

    std::wstring probe_log_path()
    {
        wchar_t temp_path[MAX_PATH] {};
        const DWORD length = ::GetTempPathW(MAX_PATH, temp_path);

        std::wstring path(temp_path, length);
        path += L"mafia2desdk_entity_probe.log";
        return path;
    }

    void write_report()
    {
        std::ostringstream out;

        m2de::Sdk sdk;
        const auto attached = sdk.attach();
        if (!attached)
        {
            out << "attach failed: " << attached.message() << '\n';
        }
        else
        {
            out << "module base: 0x" << std::hex << std::uppercase << sdk.base() << std::dec << '\n';

            const auto entities = sdk.entities();
            out << "estimated entities: " << entities.estimated_count() << '\n';

            const auto snapshot = entities.snapshot();
            out << "valid entities: " << snapshot.size() << '\n';

            const auto local_player = sdk.players().local_player();
            if (local_player)
            {
                out << "local player: 0x" << std::hex << std::uppercase
                    << local_player.address()
                    << " table_id=0x" << local_player.table_id()
                    << std::dec
                    << " health=" << local_player.health()
                    << '/' << local_player.max_health()
                    << " alive=" << (local_player.is_alive() ? 1 : 0) << '\n';
            }
            else
            {
                out << "local player: unavailable\n";
            }

            constexpr std::size_t max_print = 50;
            for (std::size_t i = 0; i < snapshot.size() && i < max_print; ++i)
            {
                const auto& entity = snapshot[i];
                const auto type = entity.factory_type();

                out << "0x" << std::hex << std::uppercase << entity.address() << std::dec
                    << " table_id=0x" << std::hex << std::uppercase << entity.table_id() << std::dec
                    << " instance=" << entity.instance_id()
                    << " type=";

                if (type)
                {
                    out << m2de::factory_type_name(*type);
                }
                else
                {
                    out << "Unknown(0x" << std::hex << std::uppercase
                        << static_cast<int>(entity.factory_type_byte()) << std::dec << ')';
                }

                out << " active=" << (entity.is_active() ? 1 : 0);

                if (const auto hash = entity.name_hash())
                    out << " name=0x" << std::hex << std::uppercase << hash << std::dec;

                if (const auto spatial = entity.as<m2de::EntityPosRef>())
                {
                    if (const auto pos = spatial->position())
                        out << " pos=(" << pos->x << ", " << pos->y << ", " << pos->z << ')';
                }

                out << '\n';
            }

            out << "vehicle/player candidates:\n";
            std::size_t candidate_count = 0;
            for (const auto& entity : snapshot)
            {
                const auto type = entity.factory_type();
                if (!type)
                    continue;

                const bool candidate =
                    *type == m2de::FactoryType::Car
                    || *type == m2de::FactoryType::TrafficCar
                    || *type == m2de::FactoryType::CarVehicle
                    || *type == m2de::FactoryType::TranslocatedCar
                    || *type == m2de::FactoryType::TrafficTrain
                    || *type == m2de::FactoryType::Train
                    || *type == m2de::FactoryType::Boat
                    || *type == m2de::FactoryType::Player;

                if (!candidate)
                    continue;

                ++candidate_count;
                const bool active = entity.is_active();
                out << "0x" << std::hex << std::uppercase << entity.address()
                    << " table_id=0x" << entity.table_id() << std::dec
                    << " type=" << m2de::factory_type_name(*type)
                    << " active=" << (active ? 1 : 0);

                if (const auto car = entity.as<m2de::CarRef>(); car && active)
                {
                    const auto seat_count = car->seat_count();
                    out << " seats=" << seat_count;

                    bool player_seat_found = false;
                    std::size_t player_seat_index = 0;
                    m2de::SeatRef player_seat {};
                    bool matched_by_table_id = false;

                    for (std::size_t seat_index = 0; seat_index < seat_count; ++seat_index)
                    {
                        const auto seat = car->seat_at(seat_index);
                        if (!seat)
                            continue;

                        const auto human_addr = seat->human_address();
                        if (!human_addr)
                            continue;

                        bool matches_player = local_player && human_addr == local_player.address();
                        if (!matches_player && local_player)
                        {
                            const m2de::EntityRef human_entity(human_addr);
                            if (human_entity.table_id() == local_player.table_id())
                                matches_player = true;
                        }

                        if (matches_player)
                        {
                            player_seat_found = true;
                            player_seat_index = seat_index;
                            player_seat = *seat;
                            matched_by_table_id = human_addr != local_player.address();
                            break;
                        }
                    }

                    if (player_seat_found)
                    {
                        out << " player_seat=" << player_seat_index
                            << " match=" << (matched_by_table_id ? "table_id" : "address")
                            << " seat_human=0x" << std::hex << std::uppercase
                            << player_seat.human_address()
                            << " raw_seat_type=0x" << player_seat.seat_type_raw()
                            << " lookup_keys=(0x" << player_seat.lookup_key_0()
                            << ",0x" << player_seat.lookup_key_1()
                            << ") status=0x" << player_seat.status_raw() << std::dec;
                    }
                    else
                    {
                        out << " player_seat=not-matched";
                    }

                    out << " seat_dump=";
                    for (std::size_t seat_index = 0; seat_index < seat_count; ++seat_index)
                    {
                        const auto seat = car->seat_at(seat_index);
                        if (!seat)
                        {
                            out << '[' << seat_index << ":null]";
                            continue;
                        }

                        out << '[' << seat_index
                            << ":vt_rva=0x" << std::hex << std::uppercase << seat->vtable_rva()
                            << " type=" << seat_type_name(seat->seat_type())
                            << "(0x" << seat->seat_type_raw() << ')'
                            << " keys=(0x" << seat->lookup_key_0()
                            << ",0x" << seat->lookup_key_1() << ')'
                            << " status=" << seat_status_name(seat->status())
                            << "(0x" << seat->status_raw() << ')';

                        if (const auto car_seat = seat->as_car_seat())
                        {
                            out << " flags=0x" << car_seat->flags()
                                << std::dec
                                << " door=" << car_seat->door_index()
                                << " mass=" << car_seat->weight_mass()
                                << std::hex << std::uppercase;
                        }

                        if (const auto human_addr = seat->human_address())
                        {
                            const auto human_entity = entities.from_address(human_addr);
                            if (human_entity)
                                out << " human_table=0x" << human_entity.table_id();
                            else
                                out << " human=0x" << human_addr;
                        }

                        out << std::dec << ']';
                    }
                }

                out << '\n';
            }

            out << "vehicle/player candidate count: " << candidate_count << '\n';
        }

        const auto text = out.str();

        std::ofstream file(probe_log_path(), std::ios::out | std::ios::trunc);
        file << text;

        ::OutputDebugStringA(text.c_str());
    }

    DWORD WINAPI probe_thread(LPVOID)
    {
        m2de::Sdk sdk;

        // Wait until the game is attached and the entity database is populated.
        for (int attempt = 0; attempt < 240; ++attempt)
        {
            if (sdk.attach() && sdk.entities().estimated_count() > 0)
                break;

            ::Sleep(500);
        }

        write_report();
        return 0;
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        ::DisableThreadLibraryCalls(module);

        const HANDLE thread = ::CreateThread(nullptr, 0, &probe_thread, nullptr, 0, nullptr);
        if (thread)
            ::CloseHandle(thread);
    }

    return TRUE;
}
