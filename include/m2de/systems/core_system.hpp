#pragma once

#include <cstdint>

namespace m2de
{
    // Callable view of the engine's ue::sys::core subsystem.
    //
    // The subsystem publishes itself as a single ModuleSingletonHolder slot:
    // Initialize fills it, Deinitialize clears it, I_Core::GetInstance reads
    // it and IsInitialized reports whether it is populated. Both methods
    // below are real calls into the game, resolved from their RVAs, and both
    // collapse to a safe answer when the module is not attached.
    class CoreSystem
    {
    public:
        // Whether the C_Core singleton exists yet (calls the engine's
        // IsInitialized).
        bool initialized() const noexcept;

        // Image address of the C_Core singleton, or 0 before Initialize ran.
        // The pointer stays valid for the lifetime of the Core module.
        std::uintptr_t instance() const noexcept;
    };
}
