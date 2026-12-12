#include <m2de/systems/core_system.hpp>

#include "detail/game/bindings/ue/sys/core/core.hpp"
#include "detail/memory/call.hpp"

namespace m2de
{
    namespace
    {
        namespace Core = detail::game::bindings::ue::sys::core;
    }

    bool CoreSystem::initialized() const noexcept
    {
        // Path demonstrated here: binding RVA -> declared signature ->
        // resolve_rva -> call into the game -> public method.
        const auto is_initialized =
            detail::memory::resolve_rva<Core::signatures::IsInitialized>(
                Core::functions::is_initialized);
        if (!is_initialized)
            return false;

        return is_initialized();
    }

    std::uintptr_t CoreSystem::instance() const noexcept
    {
        const auto get_instance =
            detail::memory::resolve_rva<Core::signatures::GetInstance>(
                Core::functions::get_instance);
        if (!get_instance)
            return 0;

        return reinterpret_cast<std::uintptr_t>(get_instance());
    }
}
