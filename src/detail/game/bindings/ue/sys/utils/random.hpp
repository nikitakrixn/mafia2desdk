#pragma once

#include <cstdint>

// DE ue::sys::utils::C_Random binding.
namespace m2de::detail::game::bindings::ue::sys::utils::random
{
    struct functions
    {
        static constexpr std::uintptr_t random = 0xA6CB70; // M2DE_CRandom_Random
    };
}
