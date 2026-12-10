#pragma once

#include <cstdint>

// DE ue::sys::threads module-level functions and globals.
namespace m2de::detail::game::bindings::ue::sys::threads
{
    struct functions
    {
        static constexpr std::uintptr_t initialize      = 0xA38EE0; // M2DE_ue_sys_threads_Initialize
        static constexpr std::uintptr_t deinitialize    = 0xA37B30; // M2DE_ue_sys_threads_Deinitialize
        static constexpr std::uintptr_t add_thread_prop = 0xA35790; // M2DE_S_ThreadsConfig_AddThreadProp
    };

    // I_SysThreads and C_ThreadMgr are an interface/implementation pair; the
    // ownership of these two globals is still open (no MSVC RTTI to confirm).
    struct globals
    {
        static constexpr std::uintptr_t i_sys_threads = 0x1CD6F80; // M2DE_g_ISysThreads
        static constexpr std::uintptr_t thread_mgr    = 0x1CD6F68; // M2DE_g_CThreadMgr
    };
}
