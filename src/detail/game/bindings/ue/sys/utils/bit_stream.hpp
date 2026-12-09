#pragma once

#include <cstdint>

// DE ue::sys::utils::C_BitStream binding.
namespace m2de::detail::game::bindings::ue::sys::utils::bit_stream
{
    struct functions
    {
        static constexpr std::uintptr_t write_integrity_mark = 0xA7D210; // M2DE_CBitStream_WriteIntegrityMark
    };
}
