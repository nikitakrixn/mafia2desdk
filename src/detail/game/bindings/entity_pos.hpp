#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/entity.hpp"

// DE C_EntityPos : public C_Entity binding (sizeof == 0x80, primary vtable RVA 0x186CBC8).
// Introduces the spatial frame pointer at `+0x78` and the spatial/PRS virtual
// slot range (32..42). Both C_Actor (GetEntityType == 5) and non-actor spatial
// entities such as C_TrafficCar / C_TrafficHuman / C_TrafficTrain /
// C_StaticEntity / C_DamageZone (GetEntityType == 3) inherit C_EntityPos.
namespace m2de::detail::game::bindings::entity_pos
{
    inline constexpr std::size_t class_size = 0x80;
    inline constexpr std::uintptr_t vtable_rva = 0x186CBC8; // M2DE_VT_CEntityPos (43 slots)

    struct offsets : entity::offsets
    {
        static constexpr std::ptrdiff_t frame_node = 0x78;
    };

    struct frame_offsets
    {
        static constexpr std::ptrdiff_t pos_x = 0x64;
        static constexpr std::ptrdiff_t pos_y = 0x74;
        static constexpr std::ptrdiff_t pos_z = 0x84;
    };

    struct vtable_slots : entity::vtable_slots
    {
        static constexpr std::size_t set_pos       = 32;
        static constexpr std::size_t set_dir       = 33;
        static constexpr std::size_t set_rot       = 34;
        static constexpr std::size_t set_scale     = 35;
        static constexpr std::size_t get_pos       = 36;
        static constexpr std::size_t get_dir       = 37;
        static constexpr std::size_t get_rot       = 38;
        static constexpr std::size_t get_scale     = 39;
        static constexpr std::size_t game_save_prs = 41;
        static constexpr std::size_t game_load_prs = 42;
    };

    struct functions
    {
        static constexpr std::uintptr_t scalar_deleting_dtor = 0x39F650; // M2DE_CEntityPos_ScalarDeletingDestructor
        static constexpr std::uintptr_t get_entity_type      = 0x3AC3C0; // M2DE_CEntityPos_GetEntityType (returns 3)
        static constexpr std::uintptr_t get_frame_node_stub  = 0x3AD2A0; // M2DE_CEntityPos_GetFrameNode (base stub)
        static constexpr std::uintptr_t get_frame_node_field = 0x3AD280; // returns *(this + 0x78)
        static constexpr std::uintptr_t game_save            = 0x3AAFE0; // M2DE_CEntityPos_GameSave
        static constexpr std::uintptr_t game_load            = 0x3A9BF0; // M2DE_CEntityPos_GameLoad
        static constexpr std::uintptr_t game_save_prs        = 0x3AB350; // M2DE_CEntityPos_GameSavePRS
        static constexpr std::uintptr_t game_load_prs        = 0x3AA320; // M2DE_CEntityPos_GameLoadPRS
    };
}
