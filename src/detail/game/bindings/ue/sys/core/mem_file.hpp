#pragma once

#include <cstddef>
#include <cstdint>

// DE ue::sys::core mem-file binding.
//
// Three tightly related types: the manager owns a tree of lookups, a
// description is a thin handle onto one file, and the file itself caches its
// size and its resident copy. Offsets read off GetFileSize / GetFileMemory /
// GetMemFile.
namespace m2de::detail::game::bindings::ue::sys::core
{
    struct mem_file
    {
        //  The string at +0x18 is the engine's own
        // fixed-capacity string type: the inline buffer holds up to 0x0F
        // bytes and anything longer is a pointer at +0x18 with the capacity
        // at +0x30. Total size not pinned down yet - the last field anyone
        // touches is the size override at +0x50.
        struct file
        {
            struct offsets
            {
                static constexpr std::ptrdiff_t path         = 0x18; // C_String: inline buffer or heap pointer
                static constexpr std::ptrdiff_t path_capacity = 0x30; // >= 0x10 means the pointer form is live
                static constexpr std::ptrdiff_t cached_size  = 0x38; // qword, resolved lazily by GetFileSize
                static constexpr std::ptrdiff_t memory       = 0x40; // const void*, the resident copy
                static constexpr std::ptrdiff_t size_override = 0x50; // int; negative means "use cached_size"
            };
        };

        // A handle pointing at one file. Only field anyone touches is the
        // back pointer at +0x08.
        struct description
        {
            struct offsets
            {
                static constexpr std::ptrdiff_t file = 0x08; // C_MemFile*
            };
        };

        // Owns the lookup trees. GetMemFile walks the tree at +0x08.
        struct manager
        {
            struct offsets
            {
                static constexpr std::ptrdiff_t files_by_key = 0x08; // red-black tree head, keyed by uint
            };
        };

        struct functions
        {
            // Resolves the file size, opening the file once if it has not
            // been read yet; returns the override when it is non-negative.
            static constexpr std::uintptr_t file_get_size = 0x6EC020; // M2DE_ue::sys::core::C_MemFile::GetFileSize
            // Forwards to GetFileSize on the pointed-at file.
            static constexpr std::uintptr_t description_get_size = 0x6EC090; // M2DE_ue::sys::core::C_MemFileDescription::GetFileSize
            // Resident copy of the file: `*(*(this + 8) + 0x40)`.
            static constexpr std::uintptr_t description_get_memory = 0x6EBF60; // M2DE_ue::sys::core::C_MemFileDescription::GetFileMemory
            // Looks the file up by uint key, then by hash name inside it.
            static constexpr std::uintptr_t manager_get_file = 0x6EDBA0; // M2DE_ue::sys::core::C_MemFileManager::GetMemFile
        };
    };
}
