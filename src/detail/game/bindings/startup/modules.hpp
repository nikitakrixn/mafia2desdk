#pragma once

#include <cstdint>

// DE init/deinit subsystem table (M2DE_g_InitModuleTable at RVA 0x1C27EB0,
// 29 entries of 0x28 bytes). Values are RVAs from the image base.
namespace m2de::detail::game::bindings::startup::modules
{
    struct entry
    {
        const char* name;
        std::uintptr_t init;
        std::uintptr_t done;
        std::uintptr_t shutdown;
    };

    inline constexpr std::uint32_t count = 29;

    inline constexpr entry table[] = {
        { "Memory", 0xD5B90, 0xD5BD0, 0 },
        { "Mafia2Context", 0xD5BE0, 0xD5C20, 0 },
        { "GlobalCmdLine", 0xD5C60, 0xD5C80, 0 },
        { "Threads", 0xD5D10, 0xD7D10, 0 },
        { "Profiler", 0xD5C90, 0xD5CA0, 0 },
        { "TraceServer", 0xD5CB0, 0xD5CF0, 0 },
        { "VFS", 0xD7D60, 0xD8F60, 0 },
        { "AssertHandler", 0xD7D30, 0xD7D50, 0 },
        { "UserServices", 0xAAB1B0, 0, 0 },
        { "Core", 0xD8FE0, 0xD90D0, 0 },
        { "INetMsg", 0xDA870, 0, 0 },
        { "GameLanguage", 0xDA830, 0, 0 },
        { "PreInitMafia2Framework", 0xD94A0, 0, 0 },
        { "GameFramework", 0xD9510, 0xD9960, 0 },
        { "MainWindow", 0xD9990, 0xD9EA0, 0 },
        { "SysUserServices", 0xD8F80, 0xD8FA0, 0xD8FB0 },
        { "Audio", 0xD9EF0, 0xD9F00, 0 },
        { "2DRender", 0xD8FC0, 0xD8FD0, 0 },
        { "Physics", 0xD9130, 0xD9320, 0 },
        { "Materials", 0xD93C0, 0xD93D0, 0 },
        { "Engine", 0xD93E0, 0xD9470, 0 },
        { "PreInitGameGuiModule", 0xDA850, 0, 0 },
        { "Script", 0xD9FC0, 0xDA030, 0 },
        { "SDSManagers", 0xDA0E0, 0xDA3C0, 0 },
        { "Others", 0xDA610, 0xDA720, 0 },
        { "TickedModules", 0xDA760, 0xDA7A0, 0xDA800 },
        { "Vehicle", 0xDA060, 0xDA070, 0 },
        { "CrashObject", 0xDA080, 0xDA0A0, 0 },
        { "Show", 0xD9F10, 0xD9FA0, 0 },
    };
}
