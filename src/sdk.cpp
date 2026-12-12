#include <m2de/sdk.hpp>

#include "detail/game/bindings/catalog.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    Result Sdk::attach()
    {
        return detail::runtime::initialize();
    }

    bool Sdk::attached() const noexcept
    {
        return detail::runtime::context().attached;
    }

    std::uintptr_t Sdk::base() const noexcept
    {
        return detail::runtime::context().module.base;
    }

    EntitySystem Sdk::entities() const noexcept
    {
        return {};
    }

    PlayerSystem Sdk::players() const noexcept
    {
        return {};
    }

    TickedModuleSystem Sdk::ticked_modules() const noexcept
    {
        return {};
    }

    VirtualFileSystem Sdk::filesystem() const noexcept
    {
        return {};
    }

    ModuleTable Sdk::modules() const noexcept
    {
        return {};
    }

    CommandLine Sdk::command_line() const noexcept
    {
        return {};
    }

    LuaClassRegistry Sdk::lua_classes() const noexcept
    {
        return {};
    }

    CoreSystem Sdk::core() const noexcept
    {
        return {};
    }
}
