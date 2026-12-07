#pragma once

#include <cstdint>
#include <optional>

#include <m2de/game/factory_type.hpp>
#include <m2de/game/object_ref.hpp>
#include <m2de/math/vec3.hpp>

namespace m2de
{
    class EntityRef : public ObjectRef
    {
    public:
        using ObjectRef::ObjectRef;

        // C_Entity flag bits, grounded in the DE binary.
        static constexpr std::uint32_t flag_active    = 0x00000001;
        static constexpr std::uint32_t flag_game_init = 0x00000020;

        std::uintptr_t vtable() const noexcept;
        std::uint32_t table_id() const noexcept;

        // Upper 24 bits of `table_id`, the entity instance id: the
        // entity database hashes entities by `table_id >> 8`.
        std::uint32_t instance_id() const noexcept;

        // Raw low byte of `table_id`.
        std::uint8_t factory_type_byte() const noexcept;

        // Named factory type, or std::nullopt for a byte the SDK does not know.
        std::optional<FactoryType> factory_type() const noexcept;

        // Raw C_Entity flags (`+0x28`).
        std::uint32_t flags() const noexcept;

        // True while the entity is active (`flags & 0x1`).
        bool is_active() const noexcept;

        // 64-bit entity name hash (`+0x30`), 0 for unnamed entities.
        std::uint64_t name_hash() const noexcept;

        std::uintptr_t frame_node() const noexcept;

        // Position read from the frame-node transform.
        //
        // Returns std::nullopt when the frame node is missing, the transform is
        // not finite, or the transform is still uninitialized (denormal values).
        std::optional<math::Vec3> position() const noexcept;
    };
}
