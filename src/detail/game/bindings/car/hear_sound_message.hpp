#pragma once

#include <cstddef>
#include <cstdint>

// DE C_CarHearSoundMessage binding, posted by M2DE_CCar_SoundArrived.
namespace m2de::detail::game::bindings::car::hear_sound_message
{
    inline constexpr std::uintptr_t vtable_rva = 0x18E8B80; // M2DE_VT_CCarHearSoundMessage
    inline constexpr std::uint32_t message_id = 0x120001;

    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor = 0;
        static constexpr std::size_t game_save     = 5;
        static constexpr std::size_t game_load     = 6;
    };

    struct functions
    {
        static constexpr std::uintptr_t game_save = 0x391450; // M2DE_C_EntityMessage_GameSave
        static constexpr std::uintptr_t game_load = 0x3914D0; // M2DE_C_EntityMessage_GameLoad
    };
}
