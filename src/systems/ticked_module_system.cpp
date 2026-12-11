#include <m2de/systems/ticked_module_system.hpp>

#include "detail/game/bindings/ticked_module_manager.hpp"
#include "detail/memory/read.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    namespace
    {
        // The binding is a struct holding `globals`, not a namespace.
        using Registry = detail::game::bindings::ticked_module_manager;

        // Absolute address of the live module count, or 0 when the module is
        // not attached.
        std::uintptr_t count_address() noexcept
        {
            const auto& ctx = detail::runtime::context();
            if (!ctx.attached || ctx.module.base == 0)
                return 0;

            return ctx.module.base + Registry::globals::all_modules_count;
        }
    }

    std::size_t TickedModuleSystem::count() const noexcept
    {
        const auto address = count_address();
        if (address == 0)
            return 0;

        const auto value = detail::memory::try_read<std::uint32_t>(address);
        if (!value)
            return 0;

        // Never trust a value that is about to be used as an iteration
        // bound: clamp it to the capacity the engine itself enforces.
        const auto raw = static_cast<std::uint64_t>(*value);
        const auto capacity =
            static_cast<std::uint64_t>(detail::game::bindings::ticked_module_capacity);
        return static_cast<std::size_t>(raw < capacity ? raw : capacity);
    }

    std::uintptr_t TickedModuleSystem::module(std::size_t index) const noexcept
    {
        if (index >= count())
            return 0;

        const auto& ctx = detail::runtime::context();
        if (!ctx.attached || ctx.module.base == 0)
            return 0;

        const auto address = ctx.module.base + Registry::globals::all_modules
                           + index * sizeof(std::uintptr_t);

        const auto slot = detail::memory::try_read<std::uintptr_t>(address);
        if (!slot || !detail::memory::is_probably_valid_address(*slot))
            return 0;

        return *slot;
    }
}
