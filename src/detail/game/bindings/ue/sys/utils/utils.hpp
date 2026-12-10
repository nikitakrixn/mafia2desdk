#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::sys::utils module binding: lifecycle of the XML/stream utilities
// subsystem driven by the TraceServer entry of the init table.
//
// Initialize() allocates, in order:
//   1. a 4-byte object                      (global utils_object_small)
//   2. a 40-byte list container             (global utils_list_container)
//   3. 3 input streams  x 240 bytes         (C_XmlHolder::m_InputStreams)
//   4. 3 output streams x 232 bytes         (C_XmlHolder::m_OutputStreams)
//   5. a 536-byte C_PriorityStreamManager   (global priority_stream_manager)
//
// The stream objects are built from std::ios_base::init and
// std::streambuf::basic_streambuf, so those two CRT helpers are recorded
// here as part of the same graph instead of a separate header.
namespace m2de::detail::game::bindings::ue::sys::utils
{
    struct functions
    {
        static constexpr std::uintptr_t initialize   = 0xA66D00;  // M2DE_ue_sys_utils_Initialize
        static constexpr std::uintptr_t init_str     = 0xA66900;  // M2DE_ue_sys_utils_InitStr
        static constexpr std::uintptr_t release_str  = 0xA72AA0;  // nullsub_85 (ReleaseStr stub)
        static constexpr std::uintptr_t deinitialize = 0xA5DEA0;  // M2DE_ue_sys_utils_Deinitialize

        // Returns the global priority_stream_manager.
        static constexpr std::uintptr_t get_priority_stream_manager = 0xA65080; // M2DE_ue_sys_utils_GetPriorityStreamManager
        // Returns the global utils_list_container.
        static constexpr std::uintptr_t get_list_container          = 0xA65850; // sub_140A65850
    };

    // CRT helpers used while constructing the six stream objects.
    struct stl_helpers
    {
        static constexpr std::uintptr_t ios_base_init       = 0x16DA90; // M2DE_std_ios_base_Init
        static constexpr std::uintptr_t streambuf_ctor      = 0xEDA60;  // M2DE_std_streambuf_BasicStreambuf
        static constexpr std::uintptr_t streambuf_ctor_mode = 0xA4A040; // derived streambuf ctor, mode 1 = input / 2 = output
    };

    struct globals
    {
        // 4-byte object created by Initialize, cleared by Deinitialize.
        // The reference build leaves it unnamed; a predicate reads it.
        static constexpr std::uintptr_t utils_object_small     = 0x30D7540;
        // 40-byte list container (24 bytes in the reference build), also
        // unnamed there. Exposed by a getter.
        static constexpr std::uintptr_t utils_list_container   = 0x30D7548;
        // 536-byte C_PriorityStreamManager (see priority_stream_manager.hpp),
        // destroyed by Deinitialize.
        static constexpr std::uintptr_t priority_stream_manager = 0x30D74D8; // M2DE_g_PriorityStreamManager

        static constexpr std::size_t utils_object_small_size   = 4;
        static constexpr std::size_t utils_list_container_size = 40;
    };
}
