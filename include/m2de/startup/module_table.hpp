#pragma once

#include <cstddef>
#include <string_view>

namespace m2de
{
    // Read-only view of the engine's init/deinit subsystem table.
    //
    // C_InitDone walks this table during startup: every row names one
    // subsystem and carries its init, done and shutdown callbacks plus a flag
    // recording whether init has already run. The table is the same thing the
    // startup binding calls `M2DE_g_InitModuleTable`.
    //
    // Nothing here mutates engine state - the callbacks themselves are not
    // exposed, because invoking a subsystem's init or shutdown a second time
    // is not something the SDK should do on the caller's behalf.
    class ModuleTable
    {
    public:
        // Number of registered subsystems. This is a real call into the game
        // (C_InitDone::GetModuleCount), clamped to the row count the SDK
        // knows about, and 0 when the module is not attached.
        std::size_t size() const noexcept;

        // Name of the subsystem at `index` (for example "Memory", "Threads",
        // "VFS"). Empty when out of range, unreadable or not attached.
        //
        // The returned view points into the game image and stays valid for
        // the lifetime of the process.
        std::string_view name(std::size_t index) const noexcept;

        // Whether the subsystem's init callback has already run.
        bool initialized(std::size_t index) const noexcept;

        // True when the table itself was located in the attached module.
        bool valid() const noexcept;
    };
}
