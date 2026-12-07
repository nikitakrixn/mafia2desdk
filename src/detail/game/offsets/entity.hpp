#pragma once

#include <cstddef>

// Layout grounded in the DE binary.
namespace m2de::detail::game::offsets::entity
{
    // C_Entity (sizeof 0x78).
    inline constexpr std::ptrdiff_t vtable           = 0x00;
    inline constexpr std::ptrdiff_t table_id         = 0x24;
    inline constexpr std::ptrdiff_t flags            = 0x28;
    inline constexpr std::ptrdiff_t name_hash        = 0x30;
    inline constexpr std::ptrdiff_t init_props       = 0x38;

    // C_Actor begins at +0x78 (C_Entity is exactly 0x78 bytes).
    inline constexpr std::ptrdiff_t frame_node       = 0x78;
    inline constexpr std::ptrdiff_t owner            = 0x80;
    inline constexpr std::ptrdiff_t actions_begin    = 0x88;
    inline constexpr std::ptrdiff_t actions_end      = 0x90;
    inline constexpr std::ptrdiff_t actions_capacity = 0x98;
    inline constexpr std::ptrdiff_t action_slot      = 0xA0;
}

namespace m2de::detail::game::offsets::entity_frame
{
    inline constexpr std::ptrdiff_t pos_x = 0x64;
    inline constexpr std::ptrdiff_t pos_y = 0x74;
    inline constexpr std::ptrdiff_t pos_z = 0x84;
}
