#pragma once

#include <cstdint>

namespace m2de
{
    // Read-only handle on the engine's virtual file system.
    //
    // The VFS is a process-wide singleton behind a getter that only reads one
    // global, so asking for it is always safe: it reports "not ready" until
    // the VFS init step has run and the singleton has been published.
    class VirtualFileSystem
    {
    public:
        // Image address of the engine's VFS singleton, or 0 when the game is
        // not attached or the VFS module has not been initialised yet. The
        // pointer stays valid for the lifetime of the VFS module.
        std::uintptr_t instance() const noexcept;

        // Whether the VFS singleton exists yet.
        bool ready() const noexcept;
    };
}
