#pragma once

#include <m2de/game/human_ref.hpp>

namespace m2de
{
    // View of C_Player2 : public C_Human2 (sizeof == 0x528, FactoryType::Player 0x10).
    class PlayerRef : public Human2Ref
    {
    public:
        constexpr PlayerRef() noexcept = default;
        using Human2Ref::Human2Ref;
        explicit PlayerRef(EntityRef entity) noexcept;

        static bool can_wrap(EntityRef entity) noexcept;
    };
}
