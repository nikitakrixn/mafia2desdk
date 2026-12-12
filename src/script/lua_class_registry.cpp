#include <m2de/script/lua_class_registry.hpp>

#include "detail/game/bindings/ue/sys/lua/lua.hpp"
#include "detail/memory/read.hpp"
#include "detail/runtime/context.hpp"

namespace m2de
{
    namespace
    {
        // The binding header holds `functions`, `class_record` and `globals`
        // in a namespace, so this is a namespace alias.
        namespace Bindings = detail::game::bindings::ue::sys::lua;

        // Registry vector header: +0x00 allocator, +0x08 first, +0x10 last,
        // +0x18 endcap. The layout was read off M2DE_ue_sys_lua_LuaRegisterCPPClass,
        // which computes the record count as (last - first) / 0x28.
        struct VectorHeader
        {
            std::uintptr_t allocator;
            std::uintptr_t first;
            std::uintptr_t last;
            std::uintptr_t endcap;
        };

        constexpr std::size_t record_size = Bindings::class_record::size;

        // Sanity bound: the canonical name table holds 180 entries, so any
        // larger count means the header was read wrong.
        constexpr std::size_t maximum_records = 1024;

        std::uintptr_t image_base() noexcept
        {
            const auto& ctx = detail::runtime::context();
            if (!ctx.attached || ctx.module.base == 0)
                return 0;

            return ctx.module.base;
        }

        std::optional<VectorHeader> header() noexcept
        {
            const auto base = image_base();
            if (base == 0)
                return std::nullopt;

            const auto head = detail::memory::try_read<VectorHeader>(
                base + Bindings::globals::class_registry);
            if (!head)
                return std::nullopt;

            // A vector the engine has not written yet keeps every pointer
            // null: that is an empty registry, not a broken one.
            if (head->first == 0 && head->last == 0 && head->endcap == 0)
                return head;

            if (head->first == 0 || head->last < head->first || head->endcap < head->last)
                return std::nullopt;

            if ((head->last - head->first) % record_size != 0)
                return std::nullopt;

            return head;
        }

        std::size_t record_count(const VectorHeader& head) noexcept
        {
            if (head.first == 0)
                return 0;

            const auto count = (head.last - head.first) / record_size;
            if (count == 0 || count > maximum_records)
                return 0;

            return static_cast<std::size_t>(count);
        }
    }

    bool LuaClassRegistry::ready() const noexcept
    {
        return header().has_value();
    }

    std::size_t LuaClassRegistry::size() const noexcept
    {
        const auto head = header();
        if (!head)
            return 0;

        return record_count(*head);
    }

    std::optional<LuaClassRegistry::ClassInfo> LuaClassRegistry::at(std::size_t index) const noexcept
    {
        const auto head = header();
        if (!head)
            return std::nullopt;

        if (index >= record_count(*head))
            return std::nullopt;

        const auto address = head->first + index * record_size;

        const auto name_pointer = detail::memory::try_read<std::uintptr_t>(
            address + Bindings::class_record::offsets::name);
        const auto linked_pointer = detail::memory::try_read<std::uintptr_t>(
            address + Bindings::class_record::offsets::linked_name);
        const auto flags = detail::memory::try_read<std::uint32_t>(
            address + Bindings::class_record::offsets::flags);
        const auto id = detail::memory::try_read<std::int32_t>(
            address + Bindings::class_record::offsets::id);

        if (!name_pointer || !linked_pointer || !flags || !id)
            return std::nullopt;

        std::string_view name;
        if (*name_pointer != 0)
        {
            const auto text = detail::memory::try_read_c_string(*name_pointer, 256);
            if (!text)
                return std::nullopt;

            name = *text;
        }

        // A missing or unreadable cross-link is not fatal: the record still
        // carries a usable class name.
        std::string_view linked_name;
        if (*linked_pointer != 0)
        {
            if (const auto text = detail::memory::try_read_c_string(*linked_pointer, 256))
                linked_name = *text;
        }

        return ClassInfo { name, linked_name, *flags, *id };
    }

    std::optional<std::size_t> LuaClassRegistry::find(std::string_view class_name) const noexcept
    {
        if (class_name.empty())
            return std::nullopt;

        const auto count = size();
        for (std::size_t index = 0; index < count; ++index)
        {
            const auto info = at(index);
            if (info && info->name == class_name)
                return index;
        }

        return std::nullopt;
    }

    std::vector<LuaClassRegistry::ClassInfo> LuaClassRegistry::snapshot() const
    {
        std::vector<ClassInfo> result;
        result.reserve(size());

        const auto count = size();
        for (std::size_t index = 0; index < count; ++index)
        {
            if (auto info = at(index))
                result.push_back(*info);
        }

        return result;
    }

    std::size_t LuaClassRegistry::canonical_count() const noexcept
    {
        if (image_base() == 0)
            return 0;

        constexpr auto span = Bindings::globals::canonical_names_end
                            - Bindings::globals::canonical_names;
        return span / static_cast<std::ptrdiff_t>(sizeof(std::uintptr_t));
    }

    std::optional<std::string_view> LuaClassRegistry::canonical_name(std::size_t index) const noexcept
    {
        const auto base = image_base();
        if (base == 0 || index >= canonical_count())
            return std::nullopt;

        const auto slot = base + Bindings::globals::canonical_names
                        + index * sizeof(std::uintptr_t);

        const auto pointer = detail::memory::try_read<std::uintptr_t>(slot);
        if (!pointer || *pointer == 0)
            return std::nullopt;

        return detail::memory::try_read_c_string(*pointer, 256);
    }
}
