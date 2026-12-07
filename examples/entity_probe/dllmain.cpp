#include <Windows.h>

#include <m2de/sdk.hpp>

#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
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
