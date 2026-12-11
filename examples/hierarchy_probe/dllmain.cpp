#include <Windows.h>

#include <m2de/sdk.hpp>

#include <fstream>
#include <sstream>
#include <string>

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

    std::wstring log_path()
    {
        wchar_t temp_path[MAX_PATH] {};
        const DWORD length = ::GetTempPathW(MAX_PATH, temp_path);

        std::wstring path(temp_path, length);
        path += L"mafia2desdk_hierarchy_probe.log";
        return path;
    }

    const char* class_name(m2de::EntityRef entity)
    {
        if (entity.as<m2de::CarRef>())
            return "Car";
        if (entity.as<m2de::ActorVehicleRef>())
            return "ActorVehicle";
        if (entity.as<m2de::PlayerRef>())
            return "Player";
        if (entity.as<m2de::Human2Ref>())
            return "Human2";
        if (entity.as<m2de::ActorRef>())
            return "Actor";
        if (entity.as<m2de::EntityPosRef>())
            return "EntityPos";
        return "Entity";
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
            out << "module base: 0x" << std::hex << std::uppercase << sdk.base()
                << std::dec << '\n';

            // Startup subsystem table: a real call into C_InitDone followed by
            // guarded reads of the rows it walks.
            const auto modules = sdk.modules();
            out << "modules: " << modules.size() << " (table "
                << (modules.valid() ? "ok" : "missing") << ")\n";

            for (std::size_t index = 0; index < modules.size(); ++index)
            {
                out << "  [" << index << "] " << modules.name(index)
                    << " initialized=" << (modules.initialized(index) ? 1 : 0)
                    << '\n';
            }

            // Engine-side command line accessors, called through their
            // declared signatures.
            const auto command_line = sdk.command_line();
            out << "command line: " << (command_line.valid() ? "ok" : "missing");
            if (const auto telemetry = command_line.find("RADTelemetryIP"))
            {
                out << ", RADTelemetryIP params="
                    << command_line.parameter_count(*telemetry)
                    << " value=" << command_line.parameter(*telemetry);
            }
            else
            {
                out << ", RADTelemetryIP absent";
            }
            out << '\n';

            // Virtual file system singleton: one guarded read of the global
            // the engine's own getter returns.
            const auto vfs = sdk.filesystem();
            out << "vfs: " << (vfs.ready() ? "ready" : "not ready");
            if (vfs.ready())
            {
                out << " instance=0x" << std::hex << std::uppercase << vfs.instance()
                    << std::dec;
            }
            out << '\n';

            // Ticked-module registry: guarded reads of the fixed array and
            // the live count next to it.
            const auto ticked = sdk.ticked_modules();
            out << "ticked modules: " << ticked.count() << '\n';

            for (std::size_t index = 0; index < ticked.count(); ++index)
            {
                out << "  [" << index << "] 0x" << std::hex << std::uppercase
                    << ticked.module(index) << std::dec << '\n';
            }

            std::size_t entities = 0;
            std::size_t actors = 0;
            std::size_t humans = 0;
            std::size_t players = 0;
            std::size_t vehicles = 0;
            std::size_t cars = 0;

            sdk.entities().for_each(
                [&](m2de::EntityRef entity)
                {
                    ++entities;

                    if (entity.as<m2de::ActorRef>())
                        ++actors;
                    if (entity.as<m2de::Human2Ref>())
                        ++humans;
                    if (entity.as<m2de::PlayerRef>())
                        ++players;
                    if (entity.as<m2de::ActorVehicleRef>())
                        ++vehicles;
                    if (entity.as<m2de::CarRef>())
                        ++cars;

                    out << std::hex << std::uppercase << '#' << entity.address()
                        << " table_id=0x" << entity.table_id()
                        << std::dec << " class=" << class_name(entity);

                    if (const auto spatial = entity.as<m2de::EntityPosRef>())
                    {
                        if (const auto pos = spatial->position())
                            out << " pos=(" << pos->x << ", " << pos->y << ", " << pos->z << ')';
                    }

                    if (const auto human = entity.as<m2de::Human2Ref>())
                    {
                        out << " health=" << human->health() << '/' << human->max_health()
                            << " alive=" << (human->is_alive() ? 1 : 0);
                    }

                    if (const auto car = entity.as<m2de::CarRef>())
                    {
                        out << " seats=" << car->seat_count() << " doors=" << car->door_count()
                            << '\n';

                        for (std::size_t index = 0; index < car->seat_count(); ++index)
                        {
                            const auto seat = car->seat_at(index);
                            if (!seat)
                                continue;

                            out << "  [" << index << "] "
                                << seat_type_name(seat->seat_type())
                                << " status=" << seat_status_name(seat->status())
                                << " keys=(" << seat->lookup_key_0() << ','
                                << seat->lookup_key_1() << ')';

                            if (const auto occupant = seat->human_address())
                                out << " human=0x" << std::hex << std::uppercase
                                    << occupant << std::dec;

                            if (const auto car_seat = seat->as_car_seat())
                            {
                                out << " flags=0x" << std::hex << std::uppercase
                                    << car_seat->flags() << std::dec
                                    << " door=" << car_seat->door_index()
                                    << " mass=" << car_seat->weight_mass();
                            }

                            out << '\n';
                        }
                    }
                    else
                    {
                        out << '\n';
                    }
                });

            out << "entities: " << entities << ", actors: " << actors
                << ", humans: " << humans << ", players: " << players
                << ", vehicles: " << vehicles << ", cars: " << cars << '\n';
        }

        const auto text = out.str();

        std::ofstream file(log_path(), std::ios::out | std::ios::trunc);
        file << text;

        ::OutputDebugStringA(text.c_str());
    }

    DWORD WINAPI probe_thread(LPVOID)
    {
        m2de::Sdk sdk;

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
