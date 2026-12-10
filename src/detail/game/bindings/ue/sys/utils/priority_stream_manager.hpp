#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::sys::utils::C_PriorityStreamManager binding.
//
// One instance is built by ue::sys::utils::Initialize and torn down by
// ue::sys::utils::Deinitialize; the global it is stored in and the accessor
// ue::sys::utils::GetPriorityStreamManager live in utils.hpp.
namespace m2de::detail::game::bindings::ue::sys::utils::priority_stream_manager
{
    struct functions
    {
        // C_PriorityStreamManager(this, thread_count)
        static constexpr std::uintptr_t construct = 0xA4AD50; // M2DE_C_PriorityStreamManager_Ctor
    };

    inline constexpr std::size_t object_size = 536;
}
