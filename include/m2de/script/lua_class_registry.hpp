#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace m2de
{
    // Read-only view over the engine's Lua class registry
    // (ue::sys::lua): the vector that LuaRegisterCPPClass appends a record to
    // and LuaReflectCPPClasses rebuilds from the canonical name table.
    //
    // Everything here is a guarded read of game memory - no engine code is
    // executed, so the class is safe to use from any thread while the game is
    // attached. Returned strings borrow game memory and stay valid only while
    // the game image stays mapped.
    class LuaClassRegistry
    {
    public:
        // One 0x28-byte registry record, read field by field.
        struct ClassInfo
        {
            // Class name (record +0x00); also the key the canonical name
            // table is matched against. Empty when the record stores no
            // pointer.
            std::string_view name;

            // Second name the record is cross-linked to (record +0x08).
            std::string_view linked_name;

            // Record flags (record +0x20).
            std::uint32_t flags {};

            // Index of the counterpart record, -1 until linked and rewritten
            // by the registry reindex step (record +0x24).
            std::int32_t id {-1};
        };

        // Whether the registry container itself could be read. False when the
        // game is not attached or the header does not describe a vector.
        bool ready() const noexcept;

        // Number of records currently in the registry; 0 when the game is not
        // attached, nothing is registered yet, or the header is implausible.
        std::size_t size() const noexcept;

        // Record at `index`, or std::nullopt when the index is out of range
        // or the record (or its class-name string) cannot be read.
        std::optional<ClassInfo> at(std::size_t index) const noexcept;

        // Index of the record whose class name equals `class_name`.
        std::optional<std::size_t> find(std::string_view class_name) const noexcept;

        // Every readable record, in registry order.
        std::vector<ClassInfo> snapshot() const;

        // The canonical class-name table the registry is matched against:
        // a fixed array of const char* living in the image.
        std::size_t canonical_count() const noexcept;
        std::optional<std::string_view> canonical_name(std::size_t index) const noexcept;
    };
}
