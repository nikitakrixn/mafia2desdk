#pragma once

#include <cstdint>

// DE ue::game::camera binding.
namespace m2de::detail::game::bindings::ue::game::camera
{
    struct camera_gfx
    {
        struct functions
        {
            static constexpr std::uintptr_t resume_all = 0xE7E070; // M2DE_ue_game_camera_C_CameraGfx_ResumeAll
        };
    };

    struct async_interior_analyzer
    {
        struct functions
        {
            static constexpr std::uintptr_t update = 0xE82280; // M2DE_ue_game_camera_C_AsyncInteriorAnalyzer_Update
        };
    };
}
