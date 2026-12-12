#pragma once

#include <cstdint>

// DE ue::sys::threads module-level functions and globals.
namespace m2de::detail::game::bindings::ue::sys::threads
{
    struct functions
    {
        static constexpr std::uintptr_t initialize      = 0xA38EE0; // M2DE_ue_sys_threads_Initialize
        static constexpr std::uintptr_t deinitialize    = 0xA37B30; // M2DE_ue_sys_threads_Deinitialize

        // Fills a T_ThreadId: +0x00 GetCurrentThreadId(), +0x08 optional
        // reference-counted thread object.
        static constexpr std::uintptr_t get_actual_thread_id = 0xA387C0; // M2DE_ue_sys_threads_GetActualThreadId
    };

    // I_SysThreads::GetInstance() returns the C_ThreadMgr instance
    // (m2de global i_sys_threads). The class of the second global
    // (thread_mgr) is still unresolved.
    struct globals
    {
        static constexpr std::uintptr_t i_sys_threads = 0x1CD6F80; // M2DE_g_ISysThreads
        static constexpr std::uintptr_t thread_mgr    = 0x1CD6F68; // M2DE_g_CThreadMgr
    };
}
