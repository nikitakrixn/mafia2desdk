#pragma once

#include <cstdint>

// DE C_CommandLine binding.
namespace m2de::detail::game::bindings::startup::command_line
{
    struct functions
    {
        static constexpr std::uintptr_t construct                = 0x3D1470; // M2DE_C_CommandLine::C_CommandLine
        static constexpr std::uintptr_t destruct                 = 0x3D32F0; // M2DE_C_CommandLine__dtor
        static constexpr std::uintptr_t process                  = 0x3F4570; // M2DE_C_CommandLine::ProcessCommandLine
        static constexpr std::uintptr_t find_command             = 0x3E20B0; // M2DE_C_CommandLine::FindCommand
        static constexpr std::uintptr_t get_command_param        = 0x3E91B0; // M2DE_C_CommandLine::GetCommandParam
        static constexpr std::uintptr_t get_command_params_count = 0x3E9200; // M2DE_C_CommandLine::GetCommandParamsCount
    };

    struct globals
    {
        static constexpr std::uintptr_t instance = 0x1CAF780; // M2DE_g_CommandLine
    };
}
