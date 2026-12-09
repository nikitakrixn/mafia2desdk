#pragma once

#include <cstddef>
#include <cstdint>

#include "detail/game/bindings/entity_pos.hpp"

// DE C_Actor : public C_EntityPos binding (sizeof == 0xA8, primary vtable RVA 0x186D050).
namespace m2de::detail::game::bindings::actor
{
    inline constexpr std::size_t class_size = 0xA8;
    inline constexpr std::uintptr_t vtable_rva = 0x186D050; // M2DE_VT_CActor (50 slots)

    struct offsets : entity_pos::offsets
    {
        static constexpr std::ptrdiff_t owner            = 0x80;
        static constexpr std::ptrdiff_t actions_begin    = 0x88;
        static constexpr std::ptrdiff_t actions_end      = 0x90;
        static constexpr std::ptrdiff_t actions_capacity = 0x98;
        static constexpr std::ptrdiff_t action_slot      = 0xA0;
    };

    using frame_offsets = entity_pos::frame_offsets;

    struct vtable_slots : entity_pos::vtable_slots
    {
        static constexpr std::size_t get_camera_point            = 43;
        static constexpr std::size_t set_frame                   = 44;
        static constexpr std::size_t set_owner                   = 45;
        static constexpr std::size_t get_ap_script_params        = 46;
        static constexpr std::size_t is_dead                     = 47;
        static constexpr std::size_t enable_underwater_detection = 48;
        static constexpr std::size_t get_underwater_status       = 49;
    };

    // C_ActorActivateMessage broadcast from C_Actor::OnActivate.
    struct activate_message
    {
        static constexpr std::uintptr_t vtable_rva = 0x186CFE8; // M2DE_VT_CActorActivateMessage
        static constexpr std::uint32_t message_id = 0x50004;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct                   = 0x38FB30; // M2DE_CActor_Construct
        static constexpr std::uintptr_t destructor                  = 0x39EE40; // M2DE_CActor_Destructor
        static constexpr std::uintptr_t get_entity_type             = 0x0C2F00; // M2DE_CActor_GetEntityType (returns 5)
        static constexpr std::uintptr_t get_frame_node              = 0x0C3390; // M2DE_CActor_GetFrameNode
        static constexpr std::uintptr_t game_init                   = 0x3A78C0; // M2DE_CActor_GameInit
        static constexpr std::uintptr_t game_done                   = 0x3A7100; // M2DE_CActor_GameDone
        static constexpr std::uintptr_t game_restore                = 0x3AA7E0; // M2DE_CActor_GameRestore
        static constexpr std::uintptr_t on_activate                 = 0x3B2280; // M2DE_CActor_OnActivate
        static constexpr std::uintptr_t on_deactivate               = 0x3B24A0; // M2DE_CActor_OnDeactivate
        static constexpr std::uintptr_t update                      = 0x3BCDF0; // M2DE_CActor_Update
        static constexpr std::uintptr_t set_pos                     = 0x3B9660; // M2DE_CActor_SetPos
        static constexpr std::uintptr_t set_dir                     = 0x3B8F20; // M2DE_CActor_SetDir
        static constexpr std::uintptr_t set_rot                     = 0x3B98C0; // M2DE_CActor_SetRot
        static constexpr std::uintptr_t set_scale                   = 0x3B99B0; // M2DE_CActor_SetScale
        static constexpr std::uintptr_t get_pos                     = 0x122E90; // M2DE_CActor_GetPos
        static constexpr std::uintptr_t get_dir                     = 0x11D920; // M2DE_CActor_GetDir
        static constexpr std::uintptr_t get_rot                     = 0x123810; // M2DE_CActor_GetRot
        static constexpr std::uintptr_t get_scale                   = 0x1239C0; // M2DE_CActor_GetScale
        static constexpr std::uintptr_t get_camera_point            = 0x11C7E0; // M2DE_CActor_GetCameraPoint
        static constexpr std::uintptr_t set_frame                   = 0x3B91B0; // M2DE_CActor_SetFrame
        static constexpr std::uintptr_t set_owner                   = 0x14E920; // M2DE_CActor_SetOwner
        static constexpr std::uintptr_t get_ap_script_params        = 0x0C2DA0; // M2DE_CActor_GetAPScriptParams
        static constexpr std::uintptr_t is_dead                     = 0x12A080; // M2DE_CActor_IsDead
        static constexpr std::uintptr_t enable_underwater_detection = 0x10F2C0; // M2DE_CActor_EnableUnderwaterDetection
        static constexpr std::uintptr_t get_underwater_status       = 0x124E30; // M2DE_CActor_GetUnderwaterStatus
    };
}
