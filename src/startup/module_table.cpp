#include <m2de/startup/module_table.hpp>

#include "detail/game/bindings/startup/init_done.hpp"
#include "detail/memory/call.hpp"
#include "detail/memory/read.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    namespace
    {
        namespace Table = detail::game::bindings::startup::init_done;

        // Absolute address of row `index`, or 0 when the module is not
        // attached or the index is outside the table the SDK knows about.
        std::uintptr_t row_address(std::size_t index) noexcept
        {
            const auto& ctx = detail::runtime::context();
            if (!ctx.attached || ctx.module.base == 0)
                return 0;

            if (index >= Table::module_count)
                return 0;

            return ctx.module.base + Table::globals::module_table
                 + index * Table::module_entry::size;
        }
    }

    std::size_t ModuleTable::size() const noexcept
    {
        // Path demonstrated here: binding RVA -> declared signature ->
        // resolve_rva -> call into the game -> public method.
        const auto get_module_count =
            detail::memory::resolve_rva<Table::signatures::GetModuleCount>(
                Table::functions::get_module_count);
        if (!get_module_count)
            return 0;

        const auto count = get_module_count();
        if (count <= 0)
            return 0;

        // The engine returns a compile-time constant, but never trust a
        // value that is about to be used as an iteration bound.
        const auto known = static_cast<std::int64_t>(Table::module_count);
        return static_cast<std::size_t>(count < known ? count : known);
    }

    std::string_view ModuleTable::name(std::size_t index) const noexcept
    {
        const auto row = row_address(index);
        if (row == 0)
            return {};

        const auto name_address = detail::memory::try_read<std::uintptr_t>(
            row, Table::module_entry::offsets::name);
        if (!name_address)
            return {};

        // Rows hold plain C strings; the read is guarded byte by byte.
        return detail::memory::try_read_c_string(*name_address).value_or(std::string_view {});
    }

    bool ModuleTable::initialized(std::size_t index) const noexcept
    {
        const auto row = row_address(index);
        if (row == 0)
            return false;

        const auto flag = detail::memory::try_read<std::uint8_t>(
            row, Table::module_entry::offsets::initialized);
        return flag.has_value() && *flag != 0;
    }

    bool ModuleTable::valid() const noexcept
    {
        const auto row = row_address(0);
        if (row == 0)
            return false;

        return detail::memory::try_read<std::uintptr_t>(row).has_value();
    }
}
