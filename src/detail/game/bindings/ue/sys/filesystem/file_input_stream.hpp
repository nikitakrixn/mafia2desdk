#pragma once

#include <cstdint>

// DE ue::sys::filesystem::C_FileInputStream binding: the stream Init_Engine
// opens over the material file it hands to C_MaterialManager::LoadMTL.
namespace m2de::detail::game::bindings::ue::sys::filesystem
{
    struct c_file_input_stream
    {
        struct functions
        {
            static constexpr std::uintptr_t construct   = 0xAAE0E0; // M2DE_ue::sys::filesystem::C_FileInputStream::C_FileInputStream
            static constexpr std::uintptr_t get_status  = 0xAB1050; // M2DE_ue::sys::filesystem::C_FileInputStream::GetStatus
            static constexpr std::uintptr_t destructor  = 0xAAEB50; // M2DE_ue_sys_filesystem_C_FileInputStream_dtor
        };
    };
}
