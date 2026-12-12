#pragma once

#include <cstdint>

// DE utl::C_XMLSDSLoader binding: one instance per streamed AI data kind.
namespace m2de::detail::game::bindings::utl
{
    struct xml_sds_loader_ai_brain_config_streaming
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x11FB30; // M2DE_utl_C_XMLSDSLoader_S_AIBrainConfigStreaming_GetInstance
        };
    };

    struct xml_sds_loader_ai_dyn_covers_streaming
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x11FBB0; // M2DE_utl_C_XMLSDSLoader_S_AIDynCoversStreaming_GetInstance
        };
    };
}
