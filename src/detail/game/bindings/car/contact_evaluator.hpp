#pragma once

#include <cstddef>
#include <cstdint>

// DE C_CarContactEvaluator binding (0x18 bytes), embedded in C_Car at +0x1224.
namespace m2de::detail::game::bindings::car::contact_evaluator
{
    inline constexpr std::ptrdiff_t offset_in_car = 0x1224;
    inline constexpr std::size_t class_size = 0x18;
    inline constexpr std::uintptr_t construct = 0xDF15E0; // M2DE_CCarContactEvaluator_Construct
}
