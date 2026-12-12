#pragma once

#include <cstdint>

// DE ue::sys::lua module binding: the Script row of the init table starts and
// stops the embedded Lua state.
namespace m2de::detail::game::bindings::ue::sys::lua
{
    struct functions
    {
        static constexpr std::uintptr_t initialize          = 0x7B06F0; // M2DE_ue_sys_lua_Initialize
        static constexpr std::uintptr_t deinitialize        = 0x7AFFC0; // M2DE_ue_sys_lua_Deinitialize
        static constexpr std::uintptr_t init_lua_enums_map  = 0x7B3840; // M2DE_InitLuaEnumsMap
    };
}
