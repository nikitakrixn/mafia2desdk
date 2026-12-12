#pragma once

#include <cstdint>

// DE ue::sys::database module binding.
namespace m2de::detail::game::bindings::ue::sys::database
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0x185E70; // M2DE_ue_sys_database_Initialize
        static constexpr std::uintptr_t deinitialize = 0x185050; // M2DE_ue_sys_database_Deinitialize
    };
}
