#pragma once

#include <cstdint>

#include <m2de/core/result.hpp>
#include <m2de/filesystem/virtual_file_system.hpp>
#include <m2de/game/actor_ref.hpp>
#include <m2de/game/actor_vehicle_ref.hpp>
#include <m2de/game/car_ref.hpp>
#include <m2de/game/entity_pos_ref.hpp>
#include <m2de/game/entity_ref.hpp>
#include <m2de/game/human_ref.hpp>
#include <m2de/game/player_ref.hpp>
#include <m2de/game/seat_ref.hpp>
#include <m2de/script/lua_class_registry.hpp>
#include <m2de/startup/command_line.hpp>
#include <m2de/startup/module_table.hpp>
#include <m2de/systems/core_system.hpp>
#include <m2de/systems/entity_system.hpp>
#include <m2de/systems/player_system.hpp>
#include <m2de/systems/ticked_module_system.hpp>

namespace m2de
{
    class Sdk
    {
    public:
        Result attach();
        bool attached() const noexcept;
        std::uintptr_t base() const noexcept;

        EntitySystem entities() const noexcept;
        PlayerSystem players() const noexcept;
        TickedModuleSystem ticked_modules() const noexcept;
        VirtualFileSystem filesystem() const noexcept;
        ModuleTable modules() const noexcept;
        CommandLine command_line() const noexcept;
        LuaClassRegistry lua_classes() const noexcept;
        CoreSystem core() const noexcept;
    };
}
