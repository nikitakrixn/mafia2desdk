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
        static constexpr std::uintptr_t get_class_registry   = 0x7B1640; // M2DE_ue_sys_lua_LuaGetClasses

        // LuaRegisterCPPClass: appends one class record to the registry.
        // Arguments are (class name, linked name, descriptor, flags, id).
        static constexpr std::uintptr_t register_class       = 0x7B3020; // M2DE_ue_sys_lua_LuaRegisterCPPClass

        // LuaReflectCPPClasses: walks the canonical class-name list and
        // materialises the registry records; returns the record pointer.
        static constexpr std::uintptr_t reflect_cpp_classes  = 0x7B22D0; // M2DE_ue_sys_lua_LuaReflectCPPClasses

        // LuaRegisterCPPClassData: locates the registry record by class name
        // and stores the descriptor into it (record field +0x18).
        static constexpr std::uintptr_t register_class_data  = 0x7B32A0; // M2DE_ue_sys_lua_LuaRegisterCPPClassData

        // LuaDefineRegisteredClasses: fetches the registry and reflects it.
        // Runs on every script-machine state reset.
        static constexpr std::uintptr_t define_registered_classes = 0x7B0DE0; // M2DE_ue_sys_lua_LuaDefineRegisteredClasses

        // LuaGetEnumWrappers: lazily builds the static set of enum wrappers
        // and returns a pointer to the set container.
        static constexpr std::uintptr_t get_enum_wrappers    = 0x7B1720; // M2DE_ue_sys_lua_LuaGetEnumWrappers

        // LuaRegisterEnumCreation: inserts (wrapper name, wrapper pointer)
        // into the enum-wrapper set.
        static constexpr std::uintptr_t register_enum_creation = 0x7B3310; // M2DE_ue_sys_lua_LuaRegisterEnumCreation

        // Tears the enum-wrapper set down; registered with atexit the first
        // time get_enum_wrappers runs.
        static constexpr std::uintptr_t destroy_enum_wrappers = 0x181BE90; // M2DE_ue_sys_lua_DestroyEnumWrappers
    };

    // Opaque engine types referenced by the signatures below. They are only
    // ever passed around as pointers; no field of them is bound yet.
    struct C_ClassDescriptor;
    struct C_MethodDescriptor;
    struct C_EnumWrapper;
    struct lua_State;

    // Calling conventions: DE prototypes from the decompiler, cross-checked
    // against the reference mangled names (given above each alias). The
    // reference name is what a search in the reference build finds, so the
    // alias matches it rather than the local binding member name.
    struct signatures
    {
        // __ZN2ue3sys3lua13LuaGetClassesEv
        // Returns the class-registry vector container.
        using LuaGetClasses = std::uintptr_t* (*)();

        // __ZN2ue3sys3lua19LuaRegisterCPPClassEPKcS3_PNS1_18C_MethodDescriptorEiP9lua_State
        using LuaRegisterCPPClass = std::uintptr_t (*)(
            const char* name,
            const char* linked_name,
            const C_MethodDescriptor* descriptor,
            std::uint32_t flags,
            lua_State* state);

        // __ZN2ue3sys3lua23LuaRegisterCPPClassDataEPKcPNS1_18C_MethodDescriptorE
        // Returns the descriptor pointer it stored.
        using LuaRegisterCPPClassData = std::uintptr_t (*)(
            const char* name,
            const C_MethodDescriptor* descriptor);

        // __ZN2ue3sys3lua20LuaReflectCPPClassesEP9lua_StatePNS1_17C_ClassDescriptorEmRiRmS7_RbPbbNS_2os14T_TimerValTypeIxLb0EEE
        // The four trailing out-parameters are counters owned by the caller;
        // their meaning is not resolved yet, so they stay positional. DE
        // shows them as pointers, the reference mangled name as references -
        // the same ABI.
        using LuaReflectCPPClasses = std::uintptr_t (*)(
            lua_State* state,
            C_ClassDescriptor* descriptor,
            std::size_t descriptor_count,
            int* out_1,
            std::size_t* out_2,
            std::size_t* out_3,
            bool* out_4,
            bool* out_5,
            bool flag,
            std::uint64_t timer_value);

        // __ZN2ue3sys3lua26LuaDefineRegisteredClassesEP9lua_StateRiRmS5_RbPbbNS_2os14T_TimerValTypeIxLb0EEE
        // DE prototype returns char (0/1); the exact meaning of the return
        // value is unresolved.
        using LuaDefineRegisteredClasses = std::uint8_t (*)(
            lua_State* state,
            int* out_1,
            std::size_t* out_2,
            std::size_t* out_3,
            bool* out_4,
            bool* out_5,
            bool flag,
            std::uint64_t timer_value);

        // __ZN2ue3sys3lua18LuaGetEnumWrappersEv
        // Returns the static enum-wrapper set container.
        using LuaGetEnumWrappers = std::uintptr_t* (*)();

        // __ZN2ue3sys3lua23LuaRegisterEnumCreationEPNS1_13C_EnumWrapperE
        using LuaRegisterEnumCreation = void (*)(const C_EnumWrapper* wrapper);

        // atexit handler registered by LuaGetEnumWrappers.
        using DestroyEnumWrappers = void (*)();
    };

    // One entry of the class registry vector, read straight off
    // M2DE_ue_sys_lua_LuaRegisterCPPClass.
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
            // Raw registration flags, the 4th argument of
            // LuaRegisterCPPClass. Observed in game on 0x2, 0x4, 0x5, 0x6,
            // 0x7, 0xA and 0xC; the meaning of the individual bits is not
            // resolved yet, so it stays a raw word.
            static constexpr std::ptrdiff_t flags        = 0x20; // uint32
            // Index of the counterpart record, -1 until linked, rewritten by
            // reindex_class_registry after the reorder. Confirmed in game:
            // every record with a linked_name carries the index of that base
            // record (C_EntityMessageCarCrash -> 16 = C_EntityMessage), and
            // every record without one carries -1.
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

        // Enum-wrapper set container: +0x00 allocator source (the
        // memorymanager instance), +0x08 tree root node.
        static constexpr std::uintptr_t enum_wrappers        = 0x1CBC078; // M2DE_ue_sys_lua_g_enumWrappers_set
        static constexpr std::uintptr_t enum_wrappers_header = 0x1CBC080; // M2DE_ue_sys_lua_g_enumWrappers_header
        static constexpr std::uintptr_t enum_wrappers_guard  = 0x1CBC090; // M2DE_ue_sys_lua_g_enumWrappers_guard
    };
}
