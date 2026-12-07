#pragma once

#include <cstdint>

namespace m2de::detail::game::entity_validation
{
    // Values observed on the entity table_id field. Kept internal until the
    // full entity model is mapped.
    inline constexpr std::uint32_t invalid_table_id = 0;
    inline constexpr std::uint32_t destroyed_table_id = 0xFFFFFFFFu;

    inline bool is_live_table_id(std::uint32_t table_id) noexcept
    {
        return table_id != invalid_table_id && table_id != destroyed_table_id;
    }
}
