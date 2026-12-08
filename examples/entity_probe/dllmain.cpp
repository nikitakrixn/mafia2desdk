#include <Windows.h>

#include <m2de/sdk.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
    template <typename T>
    bool read_current_process(std::uintptr_t address, T& value) noexcept
    {
        SIZE_T bytes_read = 0;
        return ::ReadProcessMemory(
                   ::GetCurrentProcess(),
                   reinterpret_cast<const void*>(address),
                   &value,
                   sizeof(T),
                   &bytes_read)
                != FALSE
            && bytes_read == sizeof(T);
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

            std::uintptr_t local_player_address = 0;
            std::uint32_t local_player_table_id = 0;
            for (const auto& entity : snapshot)
            {
                std::uint32_t table_id = 0;
                std::uint32_t flags = 0;
                if (!read_current_process(entity.address() + 0x24, table_id)
                    || (table_id & 0xFF) != static_cast<std::uint8_t>(m2de::FactoryType::Player)
                    || !read_current_process(entity.address() + 0x28, flags)
                    || (flags & m2de::EntityRef::flag_active) == 0)
                {
                    continue;
                }

                local_player_address = entity.address();
                local_player_table_id = table_id;
                break;
            }

            if (local_player_address != 0)
            {
                out << "local player: 0x" << std::hex << std::uppercase
                    << local_player_address
                    << " table_id=0x" << local_player_table_id
                    << std::dec << '\n';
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

                if (const auto pos = entity.position())
                    out << " pos=(" << pos->x << ", " << pos->y << ", " << pos->z << ')';

                out << '\n';
            }

            out << "vehicle/player candidates:\n";
            std::size_t candidate_count = 0;
            for (const auto& entity : snapshot)
            {
                std::uint32_t table_id = 0;
                std::uint32_t flags = 0;
                if (!read_current_process(entity.address() + 0x24, table_id)
                    || !read_current_process(entity.address() + 0x28, flags))
                {
                    continue;
                }

                const auto type_byte = static_cast<std::uint8_t>(table_id & 0xFF);
                const auto type = m2de::factory_type_from_byte(type_byte);
                const bool active = (flags & m2de::EntityRef::flag_active) != 0;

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
                out << "0x" << std::hex << std::uppercase << entity.address()
                    << " table_id=0x" << table_id << std::dec
                    << " type=" << m2de::factory_type_name(*type)
                    << " active=" << (active ? 1 : 0);

                if (*type == m2de::FactoryType::Car && active)
                {
                    // DE C_ActorVehicle seat vector: begin/end/capacity at
                    // +0xB0/+0xB8/+0xC0. Read via RPM so stale or invalid
                    // pointers are reported rather than faulting the game.
                    constexpr std::uintptr_t seats_begin_offset = 0xB0;
                    constexpr std::uintptr_t seats_end_offset = 0xB8;
                    constexpr std::uintptr_t seats_capacity_offset = 0xC0;
                    constexpr std::uintptr_t seat_human_offset = 0x08;
                    constexpr std::uintptr_t seat_type_offset = 0x30;
                    constexpr std::uintptr_t seat_lookup_key_0_offset = 0x34;
                    constexpr std::uintptr_t seat_lookup_key_1_offset = 0x38;
                    constexpr std::uintptr_t seat_status_offset = 0x40;
                    constexpr std::uintptr_t max_seats_to_scan = 32;

                    std::uintptr_t begin = 0;
                    std::uintptr_t end = 0;
                    std::uintptr_t capacity = 0;
                    const auto self = entity.address();
                    const bool header_read =
                        read_current_process(self + seats_begin_offset, begin)
                        && read_current_process(self + seats_end_offset, end)
                        && read_current_process(self + seats_capacity_offset, capacity);

                    if (header_read && begin == 0 && end == 0 && capacity == 0)
                    {
                        out << " seats=0 player_seat=not-matched\n";
                    }
                    else if (!header_read
                        || begin == 0
                        || end < begin
                        || capacity < end
                        || ((end - begin) % sizeof(std::uintptr_t)) != 0
                        || ((capacity - begin) % sizeof(std::uintptr_t)) != 0)
                    {
                        out << " seat_scan=invalid-vector\n";
                    }
                    else
                    {
                        const auto seat_count = (end - begin) / sizeof(std::uintptr_t);
                        if (seat_count > max_seats_to_scan)
                        {
                            out << " seat_scan=too-many(" << seat_count << ")\n";
                        }
                        else
                        {
                            bool player_seat_found = false;
                            std::size_t player_seat_index = 0;
                            std::uintptr_t player_seat_address = 0;
                            std::uintptr_t matched_human_address = 0;
                            bool matched_by_table_id = false;

                            for (std::size_t seat_index = 0;
                                 seat_index < seat_count;
                                 ++seat_index)
                            {
                                std::uintptr_t seat = 0;
                                const auto seat_slot =
                                    begin + seat_index * sizeof(std::uintptr_t);
                                if (!read_current_process(seat_slot, seat) || seat == 0)
                                    continue;

                                std::uintptr_t human = 0;
                                if (!read_current_process(seat + seat_human_offset, human)
                                    || human == 0)
                                {
                                    continue;
                                }

                                bool matches_player = human == local_player_address;
                                if (!matches_player && local_player_address != 0)
                                {
                                    std::uint32_t human_table_id = 0;
                                    if (read_current_process(
                                            human + 0x24, human_table_id)
                                        && human_table_id == local_player_table_id)
                                    {
                                        matches_player = true;
                                    }
                                }

                                if (matches_player)
                                {
                                    player_seat_found = true;
                                    player_seat_index = seat_index;
                                    player_seat_address = seat;
                                    matched_human_address = human;
                                    matched_by_table_id = human != local_player_address;
                                    break;
                                }
                            }

                            out << " seats=" << seat_count;
                            if (player_seat_found)
                            {
                                out << " player_seat=" << player_seat_index
                                    << " match="
                                    << (matched_by_table_id ? "table_id" : "address");

                                std::uint32_t seat_type = 0;
                                std::uint32_t key_0 = 0;
                                std::uint32_t key_1 = 0;
                                std::uint32_t status = 0;
                                if (read_current_process(
                                        player_seat_address + seat_type_offset, seat_type)
                                    && read_current_process(
                                        player_seat_address + seat_lookup_key_0_offset, key_0)
                                    && read_current_process(
                                        player_seat_address + seat_lookup_key_1_offset, key_1)
                                    && read_current_process(
                                        player_seat_address + seat_status_offset, status))
                                {
                                    out << " seat_human=0x" << std::hex << std::uppercase
                                        << matched_human_address
                                        << " raw_seat_type=0x" << seat_type
                                        << " lookup_keys=(0x" << key_0 << ",0x" << key_1
                                        << ") status=0x" << status << std::dec;
                                }
                                else
                                {
                                    out << " seat_fields=unreadable";
                                }
                            }
                            else
                                out << " player_seat=not-matched";

                            // Dump every seat so raw enum values can be sampled
                            // across cars without requiring the player to sit in
                            // each one. The vtable RVA identifies the concrete
                            // record type (base seat vs car seat).
                            out << " seat_dump=";
                            for (std::size_t seat_index = 0;
                                 seat_index < seat_count;
                                 ++seat_index)
                            {
                                std::uintptr_t seat = 0;
                                const auto seat_slot =
                                    begin + seat_index * sizeof(std::uintptr_t);
                                if (!read_current_process(seat_slot, seat) || seat == 0)
                                {
                                    out << '[' << seat_index << ":null]";
                                    continue;
                                }

                                std::uintptr_t vtable = 0;
                                std::uintptr_t human = 0;
                                std::uint32_t seat_type = 0;
                                std::uint32_t key_0 = 0;
                                std::uint32_t key_1 = 0;
                                std::uint32_t status = 0;
                                if (!read_current_process(seat, vtable)
                                    || !read_current_process(seat + seat_human_offset, human)
                                    || !read_current_process(seat + seat_type_offset, seat_type)
                                    || !read_current_process(seat + seat_lookup_key_0_offset, key_0)
                                    || !read_current_process(seat + seat_lookup_key_1_offset, key_1)
                                    || !read_current_process(seat + seat_status_offset, status))
                                {
                                    out << '[' << seat_index << ":unreadable]";
                                    continue;
                                }

                                const auto base = sdk.base();
                                const auto vtable_rva = (base != 0 && vtable >= base)
                                    ? vtable - base
                                    : 0;

                                out << '[' << seat_index
                                    << ":vt_rva=0x" << std::hex << std::uppercase << vtable_rva
                                    << " type=0x" << seat_type
                                    << " keys=(0x" << key_0 << ",0x" << key_1 << ')'
                                    << " status=0x" << status;
                                if (human != 0)
                                {
                                    std::uint32_t human_table_id = 0;
                                    if (read_current_process(human + 0x24, human_table_id))
                                        out << " human_table=0x" << human_table_id;
                                    else
                                        out << " human=0x" << human;
                                }
                                out << std::dec << ']';
                            }
                            out << '\n';
                        }
                    }
                }
                else
                {
                    out << '\n';
                }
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
