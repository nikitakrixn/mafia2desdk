#pragma once

#include <cstddef>
#include <cstdint>

namespace m2de
{
    // Read-only view of the engine's ticked-module registry.
    //
    // Every module that takes part in the frame loop registers itself into a
    // fixed array with a live count next to it. This wrapper only reads that
    // array - registering, unregistering or ticking a module is the engine's
    // own business and is deliberately not exposed.
    class TickedModuleSystem
    {
    public:
        // Registered modules, or 0 when the game is not attached. The engine
        // refuses entries past its capacity, and the value read here is
        // clamped to that same bound before anything iterates with it.
        std::size_t count() const noexcept;

        // Image address of the module at `index`, or 0 when the index is out
        // of range or the slot is unreadable. The pointer stays valid for as
        // long as the module stays registered.
        std::uintptr_t module(std::size_t index) const noexcept;
    };
}
