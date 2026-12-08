#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/globals.hpp"
#include "detail/memory/field.hpp"

namespace m2de::detail::game
{
    // Layout from `C_EntityDatabase` / `WorldEntityManager` constructor
    // `0x1403D1490` and `RegisterEntity` (`vtable[1]` = `0x1403D8E80`).
    namespace entity_database_offsets
    {
        inline constexpr std::ptrdiff_t count          = 0x18; // u32 primary count
        inline constexpr std::ptrdiff_t overflow_begin = 0x20; // vector<{entity*, u32}> begin
        inline constexpr std::ptrdiff_t overflow_end   = 0x28; // vector<{entity*, u32}> end
        inline constexpr std::ptrdiff_t entity_array   = 0x38; // C_Entity*[6000]
    }

    // `RegisterEntity` compares the primary count with `6000`, and the entity
    // pointer array at `+0x38` spans exactly 6000 pointers (48000 bytes).
    inline constexpr std::uint32_t primary_entity_capacity = 6000; // 0x1770

    // Overflow is a normal growing vector of 16-byte entries; the insertion
    // site imposes no fixed cap. This bound only keeps a corrupt begin/end
    // pair from producing a huge loop; it is not an engine limit.
    inline constexpr std::uint32_t overflow_sanity_limit = 1u << 20;
    inline constexpr std::uint32_t overflow_entry_size = 16;

    // Read-only view over the entity database layout.
    //
    // The primary storage is a flat `C_Entity*[6000]` at `+0x38`, indexed by the
    // hash-chain entry index. Empty slots are null; removal either nulls a slot
    // or moves another pointer into it, so a null check is sufficient.
    //
    // When the primary table is full, extra entities live in a 16-byte-per-entry
    // overflow vector (`+0x20` begin, `+0x28` end).
    class EntityDatabaseView
    {
    public:
        constexpr EntityDatabaseView() noexcept = default;

        constexpr explicit EntityDatabaseView(std::uintptr_t address) noexcept
            : address_(address)
        {
        }

        constexpr std::uintptr_t address() const noexcept
        {
            return address_;
        }

        constexpr explicit operator bool() const noexcept
        {
            return address_ != 0;
        }

        std::uint32_t primary_count() const noexcept
        {
            if (address_ == 0)
                return 0;

            const auto count = memory::try_read_field<std::uint32_t>(
                reinterpret_cast<const void*>(address_), entity_database_offsets::count);

            if (!count)
                return 0;

            return *count > primary_entity_capacity ? primary_entity_capacity : *count;
        }

        std::uint32_t overflow_count() const noexcept
        {
            if (address_ == 0)
                return 0;

            std::uintptr_t begin = 0;
            std::uintptr_t end = 0;
            if (!overflow_range(begin, end))
                return 0;

            const auto count = (end - begin) / overflow_entry_size;
            if (count > overflow_sanity_limit)
                return overflow_sanity_limit;

            return static_cast<std::uint32_t>(count);
        }

        std::uint32_t estimated_count() const noexcept
        {
            return primary_count() + overflow_count();
        }

        std::uintptr_t primary_entity_at(std::uint32_t index) const noexcept
        {
            if (address_ == 0 || index >= primary_entity_capacity)
                return 0;

            return memory::try_read_field<std::uintptr_t>(
                reinterpret_cast<const void*>(address_),
                entity_database_offsets::entity_array + static_cast<std::ptrdiff_t>(index) * 8)
                .value_or(0);
        }

        std::uintptr_t overflow_entity_at(std::uint32_t index) const noexcept
        {
            if (address_ == 0)
                return 0;

            std::uintptr_t begin = 0;
            std::uintptr_t end = 0;
            if (!overflow_range(begin, end))
                return 0;

            if (index >= (end - begin) / overflow_entry_size)
                return 0;

            return memory::try_read<std::uintptr_t>(
                begin,
                static_cast<std::ptrdiff_t>(index) * overflow_entry_size)
                .value_or(0);
        }

        template <typename Fn>
        void for_each_entity(Fn&& fn) const
        {
            if (address_ == 0)
                return;

            for (std::uint32_t index = 0; index < primary_entity_capacity; ++index)
            {
                const auto entity = primary_entity_at(index);
                if (entity != 0 && memory::is_probably_valid_address(entity))
                    fn(entity);
            }

            const auto count = overflow_count();
            for (std::uint32_t index = 0; index < count; ++index)
            {
                const auto entity = overflow_entity_at(index);
                if (entity != 0 && memory::is_probably_valid_address(entity))
                    fn(entity);
            }
        }

    private:
        // Overflow entries are 16 bytes and the vector grows dynamically, so
        // only its shape is validated here.
        bool overflow_range(std::uintptr_t& begin, std::uintptr_t& end) const noexcept
        {
            const auto begin_value = memory::try_read_field<std::uintptr_t>(
                reinterpret_cast<const void*>(address_), entity_database_offsets::overflow_begin);
            const auto end_value = memory::try_read_field<std::uintptr_t>(
                reinterpret_cast<const void*>(address_), entity_database_offsets::overflow_end);

            if (!begin_value || !end_value)
                return false;

            begin = *begin_value;
            end = *end_value;

            if (!memory::is_probably_valid_address(begin)
                || !memory::is_probably_valid_address(end)
                || end <= begin)
            {
                return false;
            }

            return (end - begin) % overflow_entry_size == 0;
        }

        std::uintptr_t address_ {};
    };

    inline EntityDatabaseView entity_database_view(std::uintptr_t module_base) noexcept
    {
        if (module_base == 0)
            return {};

        const auto* database = globals::entity_database.get(module_base);
        return EntityDatabaseView(reinterpret_cast<std::uintptr_t>(database));
    }
}
