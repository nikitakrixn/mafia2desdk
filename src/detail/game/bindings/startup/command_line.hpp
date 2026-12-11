#pragma once

#include <cstddef>
#include <cstdint>

// DE C_CommandLine binding.
//
// WinMain builds the object on its own stack, stores it in
// C_InitDone::m_CommandLine and the GlobalCmdLine init step copies that
// pointer into the `instance` global, so `instance` is a pointer to the
// object rather than the object itself.
namespace m2de::detail::game::bindings::startup::command_line
{
    // 40-byte object owning a vector of commands at +0x10; every command is
    // a 32-byte record. Offsets read straight off FindCommand/GetCommandParam.
    struct command
    {
        static constexpr std::size_t size = 32;

        struct offsets
        {
            static constexpr std::ptrdiff_t name         = 0x00; // const char*
            static constexpr std::ptrdiff_t params_begin = 0x08; // const char**
            static constexpr std::ptrdiff_t params_end   = 0x10; // const char**
        };
    };

    struct object_offsets
    {
        static constexpr std::ptrdiff_t commands_begin = 0x10;
        static constexpr std::ptrdiff_t commands_end   = 0x18;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct                = 0x3D1470; // M2DE_C_CommandLine::C_CommandLine
        static constexpr std::uintptr_t destruct                 = 0x3D32F0; // M2DE_C_CommandLine__dtor
        static constexpr std::uintptr_t process                  = 0x3F4570; // M2DE_C_CommandLine::ProcessCommandLine
        static constexpr std::uintptr_t find_command             = 0x3E20B0; // M2DE_C_CommandLine::FindCommand
        static constexpr std::uintptr_t get_command_param        = 0x3E91B0; // M2DE_C_CommandLine::GetCommandParam
        static constexpr std::uintptr_t get_command_params_count = 0x3E9200; // M2DE_C_CommandLine::GetCommandParamsCount

        // Parser internals: only ProcessCommandLine calls these, and only to
        // build up the command list while walking the raw line.
        static constexpr std::uintptr_t append_token   = 0x3D93A0; // M2DE_C_CommandLine_AppendToken
        static constexpr std::uintptr_t push_back_param = 0x400C60; // M2DE_C_CommandLine_PushBackParam
        static constexpr std::uintptr_t insert_command = 0x3C9D80; // M2DE_C_CommandLine_InsertCommand
    };

    // Calling conventions read off the decompiled bodies. `self` is the
    // object the `instance` global points at.
    struct signatures
    {
        // Case-insensitive lookup; returns the command index or -1.
        using FindCommand = std::int64_t (*)(const void* self, const char* name);

        // Parameter `which` of the command at `index`, or nullptr when the
        // index or the parameter is out of range.
        using GetCommandParam = const char* (*)(
            const void* self, std::int32_t index, std::int32_t which);

        // Parameter count of the command at `index`, or 0 when out of range.
        using GetCommandParamsCount =
            std::int64_t (*)(const void* self, std::int32_t index);

        // Parses `raw` (as returned by GetCommandLineA) into the object.
        using ProcessCommandLine = void (*)(void* self, char* raw);
    };

    struct globals
    {
        static constexpr std::uintptr_t instance           = 0x1CAF780; // M2DE_g_CommandLine
        static constexpr std::uintptr_t init_done_instance = 0x1CA1F78; // M2DE_C_InitDone::m_CommandLine
    };
}
