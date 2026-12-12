#pragma once

#include <cstdint>

// DE utl::C_XMLAdapterTraits binding for the two AI streaming kinds: whether
// the kind streams from SDS at all, and the unique type name it reports.
namespace m2de::detail::game::bindings::utl
{
    struct xml_adapter_traits_ai_brain_config_streaming
    {
        struct functions
        {
            static constexpr std::uintptr_t is_sds_load_enabled   = 0xECD7E0; // M2DE_utl_C_XMLAdapterTraits_S_AIBrainConfigStreaming_IsSDSLoadEnabled
            static constexpr std::uintptr_t stream_unique_type_name = 0xEE6EB0; // M2DE_utl_C_XMLAdapterTraits_S_AIBrainConfigStreaming_StreamUniqueTypeName
        };
    };

    struct xml_adapter_traits_ai_dyn_covers_streaming
    {
        struct functions
        {
            static constexpr std::uintptr_t is_sds_load_enabled   = 0xECD8E0; // M2DE_utl_C_XMLAdapterTraits_S_AIDynCoversStreaming_IsSDSLoadEnabled
            static constexpr std::uintptr_t stream_unique_type_name = 0xEE6F40; // M2DE_utl_C_XMLAdapterTraits_S_AIDynCoversStreaming_StreamUniqueTypeName
        };
    };
}
