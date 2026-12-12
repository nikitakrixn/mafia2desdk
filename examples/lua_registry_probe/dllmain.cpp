#include <Windows.h>

#include <m2de/sdk.hpp>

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
        path += L"mafia2desdk_lua_registry_probe.log";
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

            const auto registry = sdk.lua_classes();
            out << "registry ready: " << (registry.ready() ? 1 : 0) << '\n';
            out << "registered classes: " << registry.size() << '\n';

            for (std::size_t index = 0; index < registry.size(); ++index)
            {
                const auto info = registry.at(index);
                if (!info)
                {
                    out << '[' << index << "] <unreadable>\n";
                    continue;
                }

                out << '[' << index << "] name=" << info->name;

                if (!info->linked_name.empty())
                    out << " linked=" << info->linked_name;

                out << " flags=0x" << std::hex << std::uppercase << info->flags << std::dec
                    << " id=" << info->id << '\n';
            }

            out << "canonical names: " << registry.canonical_count() << '\n';
            for (std::size_t index = 0; index < registry.canonical_count(); ++index)
            {
                const auto name = registry.canonical_name(index);
                out << "  [" << index << "] " << (name ? *name : "<unreadable>") << '\n';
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

        // Wait until the game is attached and the Lua module has registered
        // its classes. The registry fills in module order (the Script row
        // runs before SDSManagers and the GUI rows), so wait for the count to
        // reach the canonical name table instead of stopping at the first
        // non-zero read - otherwise the last two entries are missing.
        for (int attempt = 0; attempt < 240; ++attempt)
        {
            if (sdk.attach())
            {
                const auto registry = sdk.lua_classes();
                if (registry.size() == registry.canonical_count() && registry.size() > 0)
                    break;
            }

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
