#pragma once

#include <cstdint>

// DE standard-library helpers the engine links in directly. They keep their
// original library spelling in the database, so they are collected under a
// non-standard namespace here instead of being opened as std itself.
namespace m2de::detail::game::bindings::stl
{
    struct string
    {
        struct functions
        {
            static constexpr std::uintptr_t grow        = 0xA2430;  // M2DE_std_string_Grow
            static constexpr std::uintptr_t destructor  = 0xF30B0;  // M2DE_std_string_Destructor
            static constexpr std::uintptr_t myptr       = 0x16C400; // M2DE_std_string_Myptr
        };
    };

    struct vector
    {
        struct functions
        {
            static constexpr std::uintptr_t destructor        = 0xF3680;  // M2DE_std_vector_Destructor
            static constexpr std::uintptr_t destructor_alt    = 0xF6CE0;  // M2DE_std_vector_Destructor_Alt
            static constexpr std::uintptr_t xlength_error     = 0x12CFD20; // M2DE_std_Xlength_error
        };
    };

    struct vector_int
    {
        struct functions
        {
            static constexpr std::uintptr_t allocate           = 0x16B820; // M2DE_std_vector_int_Allocate
            static constexpr std::uintptr_t free_storage       = 0x16CF50; // M2DE_std_vector_int_FreeStorage
            static constexpr std::uintptr_t push_back          = 0x16E920; // M2DE_std_vector_int_PushBack
            static constexpr std::uintptr_t copy_construct     = 0xEDB50;  // M2DE_std_vector_int_CopyConstruct
            static constexpr std::uintptr_t copy_construct_alt = 0xEDBF0;  // M2DE_std_vector_int_CopyConstruct_Alt
        };
    };

    struct vector_ptr
    {
        struct functions
        {
            static constexpr std::uintptr_t insert_reallocate = 0xE0270; // M2DE_std_vector_ptr_InsertReallocate
        };
    };

    struct vector_thread_prop
    {
        struct functions
        {
            static constexpr std::uintptr_t destructor = 0xF3D60; // M2DE_std_vector_ThreadProp_Destructor
        };
    };

    struct vector_frame_ptr
    {
        struct functions
        {
            static constexpr std::uintptr_t allocate_storage = 0x322D20; // M2DE_std_vector_CFramePtr_AllocateStorage
        };
    };
}
