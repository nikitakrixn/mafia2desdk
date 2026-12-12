#pragma once

#include <cstdint>

// DE m2::sds::ai::ns2::C_SDSResourceManager binding.
namespace m2de::detail::game::bindings::m2::sds::ai::ns2
{
    struct sds_resource_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0xEC8B50; // M2DE_m2_sds_ai_ns2_C_SDSResourceManager_GetInstance
        };
    };
}
