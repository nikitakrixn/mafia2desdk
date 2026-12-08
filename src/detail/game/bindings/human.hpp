#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/actor.hpp"

// DE C_Human2 : public I_Human2 : public C_Actor binding
// (sizeof == 0x318, factory 0x0E, primary vtable RVA 0x18E5188).
namespace m2de::detail::game::bindings::human
{
    inline constexpr std::size_t class_size = 0x318;
    inline constexpr std::uintptr_t vtable_rva = 0x18E5188; // M2DE_VT_CHuman2

    struct offsets : actor::offsets
    {
        static constexpr std::ptrdiff_t current_health = 0x148;
        static constexpr std::ptrdiff_t max_health     = 0x14C;
        static constexpr std::ptrdiff_t is_dead        = 0x161;
    };

    struct vtable_slots : actor::vtable_slots
    {
    };

    struct functions
    {
        static constexpr std::uintptr_t get_health     = 0xDA3C30; // M2DE_CHuman_GetHealth
        static constexpr std::uintptr_t get_health_max = 0xDA3C50; // M2DE_CHuman_GetHealthMax
        static constexpr std::uintptr_t is_dead        = 0x0C4690; // M2DE_CHuman_IsDead
    };

    struct car_wrapper_functions
    {
        static constexpr std::uintptr_t change_seat          = 0xD83EE0; // M2DE_CHuman2CarWrapper_ChangeSeat
        static constexpr std::uintptr_t end_drive            = 0xD968F0; // M2DE_CHuman2CarWrapper_EndDrive
        static constexpr std::uintptr_t get_in               = 0xDA4C80; // M2DE_CHuman2CarWrapper_GetIn
        static constexpr std::uintptr_t get_out              = 0xDA7050; // M2DE_CHuman2CarWrapper_GetOut
        static constexpr std::uintptr_t get_owner_seat_index = 0xDA8DA0; // M2DE_CHuman2CarWrapper_GetOwnerSeatIndex
        static constexpr std::uintptr_t reserve_seat         = 0xDC4470; // M2DE_CHuman2CarWrapper_ReserveSeat
        static constexpr std::uintptr_t start_drive          = 0xDD35F0; // M2DE_CHuman2CarWrapper_StartDrive
    };
}
