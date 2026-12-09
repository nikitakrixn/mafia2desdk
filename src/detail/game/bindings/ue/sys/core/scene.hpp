#pragma once

#include <cstdint>

// DE ue::sys::core::C_Scene binding.
namespace m2de::detail::game::bindings::ue::sys::core::scene
{
    struct functions
    {
        static constexpr std::uintptr_t add_to_scene      = 0x6CEEE0; // M2DE_CScene_AddToScene
        static constexpr std::uintptr_t remove_from_scene = 0x710CB0; // M2DE_CScene_RemoveFromScene
    };
}
