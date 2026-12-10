#pragma once

#include <cstdint>

// DE ue::sys::threads binding. Only confirmed members are listed.
namespace m2de::detail::game::bindings::ue::sys::threads
{
    struct functions
    {
        static constexpr std::uintptr_t initialize      = 0xA38EE0; // M2DE_ue_sys_threads_Initialize
        static constexpr std::uintptr_t deinitialize    = 0xA37B30; // M2DE_ue_sys_threads_Deinitialize
        static constexpr std::uintptr_t get_instance    = 0xA388A0; // M2DE_ISysThreads_GetInstance
        static constexpr std::uintptr_t add_thread_prop = 0xA35790; // M2DE_S_ThreadsConfig_AddThreadProp
    };

    struct globals
    {
        static constexpr std::uintptr_t i_sys_threads = 0x1CD6F80; // M2DE_g_ISysThreads
        static constexpr std::uintptr_t thread_mgr    = 0x1CD6F68; // M2DE_g_CThreadMgr
    };

    // C_ThreadMgr: constructed by sub_140A33780. The two globals above are
    // kept as named because I_SysThreads and C_ThreadMgr are an
    // interface/implementation pair; their exact ownership is still open.
    struct thread_mgr
    {
        static constexpr std::uintptr_t vtable_rva = 0x18A9F68;
        static constexpr std::uintptr_t construct  = 0xA33780;

        struct functions
        {
            static constexpr std::uintptr_t call_tsd_cleanup  = 0xA35B60; // M2DE_Threads_CallTSDsCleanUp
            static constexpr std::uintptr_t unregister_thread = 0xA3BD50; // M2DE_Threads_UnregisterThread
            static constexpr std::uintptr_t is_idle           = 0xA3B400; // M2DE_ThreadMgr_IsIdle
        };
    };

    struct c_thread
    {
        static constexpr std::uintptr_t destroy = 0xA37E50; // M2DE_CThread_Destroy
    };
}
