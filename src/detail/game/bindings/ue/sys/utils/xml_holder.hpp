#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::sys::utils::C_XmlHolder binding.
//
// C_XmlHolder owns two static arrays of three stream objects each; both
// arrays are laid out contiguously, so the element stride is what
// Initialize() allocates: 240 bytes for an input stream, 232 for an output
// stream. The i-th element is reached as base + stride * i.
namespace m2de::detail::game::bindings::ue::sys::utils::xml_holder
{
    struct globals
    {
        // std::istream-like objects, 3 entries.
        static constexpr std::uintptr_t input_streams  = 0x1CD7470; // M2DE_C_XmlHolder_m_InputStreams
        // std::ostream-like objects, 3 entries.
        static constexpr std::uintptr_t output_streams = 0x1CD7488; // M2DE_C_XmlHolder_m_OutputStreams

        static constexpr std::size_t stream_count = 3;
        static constexpr std::size_t input_stream_size  = 240;
        static constexpr std::size_t output_stream_size = 232;
    };
}
