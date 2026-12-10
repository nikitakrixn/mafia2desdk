#include <m2de/startup/command_line.hpp>

#include <limits>

#include "detail/game/bindings/startup/command_line.hpp"
#include "detail/memory/call.hpp"
#include "detail/memory/read.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    namespace
    {
        namespace Bindings = detail::game::bindings::startup::command_line;

        // The C_CommandLine object the engine keeps behind the global, or
        // nullptr when not attached or the global is still unset.
        const void* object_address() noexcept
        {
            const auto& ctx = detail::runtime::context();
            if (!ctx.attached || ctx.module.base == 0)
                return nullptr;

            const auto slot = detail::memory::try_read<std::uintptr_t>(
                ctx.module.base + Bindings::globals::instance);
            if (!slot || !detail::memory::is_probably_valid_address(*slot))
                return nullptr;

            return reinterpret_cast<const void*>(*slot);
        }

        // The engine's accessors take an `int`; refuse anything wider.
        bool fits_int(std::int64_t value) noexcept
        {
            return value >= 0
                && value <= static_cast<std::int64_t>(std::numeric_limits<std::int32_t>::max());
        }
    }

    std::optional<std::int64_t> CommandLine::find(const char* name) const noexcept
    {
        if (!name)
            return std::nullopt;

        const auto self = object_address();
        if (!self)
            return std::nullopt;

        const auto find_command =
            detail::memory::resolve_rva<Bindings::signatures::FindCommand>(
                Bindings::functions::find_command);
        if (!find_command)
            return std::nullopt;

        const auto index = find_command(self, name);
        if (index < 0)
            return std::nullopt;

        return index;
    }

    std::int64_t CommandLine::parameter_count(std::int64_t index) const noexcept
    {
        if (!fits_int(index))
            return 0;

        const auto self = object_address();
        if (!self)
            return 0;

        const auto count_parameters =
            detail::memory::resolve_rva<Bindings::signatures::GetCommandParamsCount>(
                Bindings::functions::get_command_params_count);
        if (!count_parameters)
            return 0;

        return count_parameters(self, static_cast<std::int32_t>(index));
    }

    std::string_view CommandLine::parameter(
        std::int64_t index, std::int32_t which) const noexcept
    {
        if (!fits_int(index) || which < 0)
            return {};

        const auto self = object_address();
        if (!self)
            return {};

        const auto get_parameter =
            detail::memory::resolve_rva<Bindings::signatures::GetCommandParam>(
                Bindings::functions::get_command_param);
        if (!get_parameter)
            return {};

        const auto text = get_parameter(
            self, static_cast<std::int32_t>(index), which);
        if (!text)
            return {};

        return detail::memory::try_read_c_string(
                   reinterpret_cast<std::uintptr_t>(text))
            .value_or(std::string_view {});
    }

    bool CommandLine::valid() const noexcept
    {
        return object_address() != nullptr;
    }
}
