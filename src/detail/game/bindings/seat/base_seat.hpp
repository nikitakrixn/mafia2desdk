#pragma once

#include <cstddef>
#include <cstdint>

// DE S_BaseSeat binding (sizeof == 0x44, vtable RVA 0x18CFE38).
namespace m2de::detail::game::bindings::seat::base_seat
{
    inline constexpr std::size_t class_size = 0x44;
    inline constexpr std::uintptr_t vtable_rva = 0x18CFE38; // M2DE_VT_S_BaseSeat (3 slots)

    struct offsets
    {
        static constexpr std::ptrdiff_t vtable       = 0x00;
        static constexpr std::ptrdiff_t human        = 0x08;
        static constexpr std::ptrdiff_t position     = 0x10;
        static constexpr std::ptrdiff_t dimensions   = 0x1C;
        static constexpr std::ptrdiff_t frame        = 0x28;
        static constexpr std::ptrdiff_t seat_type    = 0x30;
        static constexpr std::ptrdiff_t lookup_key_0 = 0x34;
        static constexpr std::ptrdiff_t lookup_key_1 = 0x38;
        static constexpr std::ptrdiff_t reserved_3c  = 0x3C;
        static constexpr std::ptrdiff_t status       = 0x40;
    };

    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor = 0;
        static constexpr std::size_t get_status    = 1;
        static constexpr std::size_t set_status    = 2;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct_default    = 0xC13CA0; // M2DE_S_BaseSeat_ConstructDefault
        static constexpr std::uintptr_t construct            = 0xC13C40; // M2DE_S_BaseSeat_Construct
        static constexpr std::uintptr_t scalar_deleting_dtor = 0xC1C2A0; // M2DE_S_BaseSeat_ScalarDeletingDestructor
        static constexpr std::uintptr_t get_status           = 0xC3A0B0; // M2DE_S_BaseSeat_GetStatus
        static constexpr std::uintptr_t set_status           = 0xC546D0; // M2DE_S_BaseSeat_SetStatus
    };
}
