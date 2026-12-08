#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "detail/memory/field.hpp"
#include "detail/runtime/context.hpp"

namespace m2de::detail::memory
{
    // Returns the primary vtable pointer stored at offset 0 of an object, or 0
    // if unreadable.
    inline std::uintptr_t vtable_of(std::uintptr_t object_address) noexcept
    {
        if (!object_address)
            return 0;

        return try_read<std::uintptr_t>(object_address).value_or(0);
    }

    // Returns the primary vtable RVA relative to the attached game module, or 0
    // if the module is not attached, the vtable is unreadable, or the vtable
    // points outside the main module image.
    inline std::uintptr_t vtable_rva_of(std::uintptr_t object_address) noexcept
    {
        const auto vtable = vtable_of(object_address);
        if (!vtable)
            return 0;

        const auto& ctx = runtime::context();
        if (!ctx.attached || ctx.module.base == 0 || ctx.module.size == 0)
            return 0;

        if (vtable < ctx.module.base)
            return 0;

        const auto rva = vtable - ctx.module.base;
        if (rva >= ctx.module.size)
            return 0;

        return rva;
    }

    // Resolves a function RVA inside the attached main module into a typed
    // function pointer, or nullptr if the module is not attached or the RVA is
    // out of bounds.
    template <typename FnPtr>
        requires std::is_pointer_v<FnPtr> && std::is_function_v<std::remove_pointer_t<FnPtr>>
    FnPtr resolve_rva(std::uintptr_t rva) noexcept
    {
        const auto& ctx = runtime::context();
        if (!ctx.attached || ctx.module.base == 0 || ctx.module.size == 0)
            return nullptr;

        if (rva == 0 || rva >= ctx.module.size)
            return nullptr;

        return reinterpret_cast<FnPtr>(ctx.module.base + rva);
    }

    // Resolves a virtual slot from an object's primary vtable into a typed
    // function pointer, verifying that both the vtable and the target function
    // reside inside the attached main module image.
    template <typename FnPtr>
        requires std::is_pointer_v<FnPtr> && std::is_function_v<std::remove_pointer_t<FnPtr>>
    FnPtr resolve_vfunc(std::uintptr_t object_address, std::size_t slot_index) noexcept
    {
        const auto& ctx = runtime::context();
        if (!ctx.attached || ctx.module.base == 0 || ctx.module.size == 0)
            return nullptr;

        const auto vtable_rva = vtable_rva_of(object_address);
        if (!vtable_rva)
            return nullptr;

        const auto slot_address = ctx.module.base + vtable_rva + slot_index * sizeof(std::uintptr_t);
        const auto target = try_read<std::uintptr_t>(slot_address);
        if (!target || *target < ctx.module.base)
            return nullptr;

        const auto target_rva = *target - ctx.module.base;
        if (target_rva >= ctx.module.size)
            return nullptr;

        return reinterpret_cast<FnPtr>(*target);
    }
}
