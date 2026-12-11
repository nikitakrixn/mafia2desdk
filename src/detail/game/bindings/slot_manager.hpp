#pragma once

#include <cstddef>
#include <cstdint>

// DE C_SlotManager binding.
//
// The manager keeps two parallel vectors: the slots themselves and the
// wrappers currently connected to a slot. A wrapper owns nothing - it points
// back at the slot it is connected to, and the slot counts how many wrappers
// reference it.
//
// Everything here was read off ConnectToFreeSlotByType and AddPreloadSlot.
namespace m2de::detail::game::bindings
{
    struct slot_manager
    {
        // Offsets from ConnectToFreeSlotByType. The object is at least 0x68
        // bytes (the refcount is the last field anyone touches); its total
        // size is not pinned down yet.
        struct slot
        {
            struct offsets
            {
                static constexpr std::ptrdiff_t wrappers_begin = 0x10; // vector<C_SlotWrapper*>
                static constexpr std::ptrdiff_t wrappers_end   = 0x18;
                static constexpr std::ptrdiff_t wrappers_cap   = 0x20;
                static constexpr std::ptrdiff_t type           = 0x50; // dword, matched against the requested type
                static constexpr std::ptrdiff_t refcount       = 0x64; // int, wrappers referencing this slot
            };
        };

        // 96-byte object. Offsets from AddPreloadSlot.
        struct slot_wrapper
        {
            static constexpr std::size_t size = 0x60;

            struct offsets
            {
                static constexpr std::ptrdiff_t vtable = 0x00;
                static constexpr std::ptrdiff_t slot   = 0x08; // C_Slot*, null until connected
                static constexpr std::ptrdiff_t state  = 0x10; // dword
                static constexpr std::ptrdiff_t name   = 0x18; // inline NUL-terminated buffer
                static constexpr std::ptrdiff_t data   = 0x58; // caller-supplied payload
            };
        };

        // The manager itself. Offsets from AddPreloadSlot /
        // ConnectToFreeSlotByType.
        struct object_offsets
        {
            static constexpr std::ptrdiff_t slots_begin   = 0x30; // vector<C_Slot*>
            static constexpr std::ptrdiff_t slots_end     = 0x38;
            static constexpr std::ptrdiff_t wrappers_begin = 0x60; // vector<C_SlotWrapper*>
            static constexpr std::ptrdiff_t wrappers_end   = 0x68;
            static constexpr std::ptrdiff_t wrappers_cap   = 0x70;
        };

        struct functions
        {
            // Adds or finds a preload slot by name and type, then appends the
            // new wrapper to the manager's wrapper vector.
            static constexpr std::uintptr_t add_preload_slot = 0x3D9140; // M2DE_CSlotManager_AddPreloadSlot
            // Connects `wrapper` to the first free slot of `type`, or fails.
            static constexpr std::uintptr_t connect_to_free_slot_by_type = 0x3DC870; // M2DE_CSlotManager_ConnectToFreeSlotByType
            // Pushes `wrapper` onto the slot's wrapper vector.
            static constexpr std::uintptr_t add_wrapper = 0x3D96F0; // M2DE_CSlotManager_AddWrapper
        };

        struct globals
        {
            // `*(base + RVA) -> C_SlotManager*`. Single indirection; every
            // connect/add entry point loads it straight into rcx.
            static constexpr std::uintptr_t instance = 0x1CAF760; // M2DE_g_SlotManager
        };

        struct vtables
        {
            static constexpr std::uintptr_t slot_wrapper = 0x186F2B0; // off_14186F2B0
        };
    };
}
