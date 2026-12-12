#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::sys::lua module binding: the Script row of the init table starts and
// stops the embedded Lua state.
namespace m2de::detail::game::bindings::ue::sys::lua
{
    struct functions
    {
        static constexpr std::uintptr_t initialize          = 0x7B06F0; // M2DE_ue_sys_lua_Initialize
        static constexpr std::uintptr_t deinitialize        = 0x7AFFC0; // M2DE_ue_sys_lua_Deinitialize

        // Sorts the class registry by name, reorders it against the canonical
        // name list and rewrites every record id to its new position. Runs
        // once; named after this behaviour, see the database comment.
        static constexpr std::uintptr_t reindex_class_registry = 0x7B3840; // M2DE_ReindexLuaClassRegistry

        // Returns the static vector of registered Lua classes; safe to call
        // at any time, it lazily constructs the vector on first use.
        static constexpr std::uintptr_t get_class_registry   = 0x7B1640; // M2DE_ue_sys_lua_GetClassRegistry
    };

    // One entry of the class registry vector, read straight off
    // M2DE_Lua_RegisterClass.
    struct class_record
    {
        static constexpr std::size_t size = 0x28;

        struct offsets
        {
            // Class name; also the key the canonical list is matched against.
            static constexpr std::ptrdiff_t name         = 0x00; // const char*
            // Second name the record is cross-linked to; id points at it.
            static constexpr std::ptrdiff_t linked_name  = 0x08; // const char*
            static constexpr std::ptrdiff_t payload      = 0x10; // 0x10 opaque bytes
            static constexpr std::ptrdiff_t flags        = 0x20; // uint32
            // Index of the counterpart record, -1 until linked, rewritten by
            // reindex_class_registry after the reorder.
            static constexpr std::ptrdiff_t id           = 0x24; // int
        };
    };

    struct globals
    {
        // One-shot guard of reindex_class_registry.
        static constexpr std::uintptr_t class_map_reindexed = 0x1CBC048; // M2DE_ue_sys_lua_g_classMapReindexed

        // Array of 180 const char* class names ending at canonical_names_end.
        static constexpr std::uintptr_t canonical_names      = 0x1C33130; // M2DE_ue_sys_lua_g_canonicalClassNames
        static constexpr std::uintptr_t canonical_names_end  = 0x1C336D0; // M2DE_ue_sys_lua_g_canonicalClassNamesEnd

        // The registry vector itself: +0x00 allocator, +0x08 first/last (one
        // 16-byte item), +0x18 endcap, guard at +0x20.
        static constexpr std::uintptr_t class_registry       = 0x1CBC0A0; // M2DE_ue_sys_lua_g_classRegistry_allocator
        static constexpr std::uintptr_t class_registry_bounds = 0x1CBC0A8; // M2DE_ue_sys_lua_g_classRegistry_bounds
        static constexpr std::uintptr_t class_registry_endcap = 0x1CBC0B8; // M2DE_ue_sys_lua_g_classRegistry_endcap
    };
}
