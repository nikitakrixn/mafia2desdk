#include <m2de/filesystem/virtual_file_system.hpp>

#include "detail/game/bindings/ue/sys/filesystem/virtual_file_system.hpp"
#include "detail/memory/global.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    namespace
    {
        // The binding is a struct holding `globals`, not a namespace.
        using Bindings =
            detail::game::bindings::ue::sys::filesystem::virtual_file_system;

        // The singleton itself, or nullptr when the game is not attached or
        // the VFS init step has not published it yet. `Global::get` already
        // rejects null and unreadable pointers, so nothing else is needed
        // here.
        const void* singleton() noexcept
        {
            const auto& ctx = detail::runtime::context();
            if (!ctx.attached || ctx.module.base == 0)
                return nullptr;

            constexpr detail::memory::Global<void, detail::memory::Indirection::Single>
                instance { Bindings::globals::instance };

            return instance.get(ctx.module.base);
        }
    }

    std::uintptr_t VirtualFileSystem::instance() const noexcept
    {
        return reinterpret_cast<std::uintptr_t>(singleton());
    }

    bool VirtualFileSystem::ready() const noexcept
    {
        return singleton() != nullptr;
    }
}
