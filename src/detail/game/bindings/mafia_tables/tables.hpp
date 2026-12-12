#pragma once

#include <cstdint>

// DE mafia_tables::C_Tables binding: the table store behind the Others row of
// the init table.
namespace m2de::detail::game::bindings::mafia_tables
{
    struct tables
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x11FD10; // M2DE_mafia_tables_C_Tables_GetInstance
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CA1FD0; // M2DE_mafia_tables_C_Tables_m_Instance
        };
    };
}
