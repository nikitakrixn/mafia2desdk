#pragma once

#include <cstdint>

// DE ue::sys::threads::C_ThreadMgr binding (concrete thread manager).
namespace m2de::detail::game::bindings::ue::sys::threads::c_thread_mgr
{
    inline constexpr std::uintptr_t vtable_rva = 0x18A9F68; // M2DE_VT_CThreadMgr

    struct functions
    {
        static constexpr std::uintptr_t construct          = 0xA33780; // M2DE_ue_sys_threads_C_ThreadMgr_ctor
        static constexpr std::uintptr_t call_tsd_cleanup   = 0xA35B60; // M2DE_Threads_CallTSDsCleanUp
        static constexpr std::uintptr_t unregister_thread  = 0xA3BD50; // M2DE_Threads_UnregisterThread
        static constexpr std::uintptr_t is_idle            = 0xA3B400; // M2DE_ThreadMgr_IsIdle
    };
}
