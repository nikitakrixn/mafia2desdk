#pragma once

#include <cstddef>
#include <cstdint>

// DE C_EntityList : public I_EntityList binding
// (primary vtable RVA 0x186F360, abstract interface vtable RVA 0x186CF50).
namespace m2de::detail::game::bindings::entity_list
{
    inline constexpr std::uintptr_t vtable_rva = 0x186F360;           // M2DE_VT_C_EntityList
    inline constexpr std::uintptr_t interface_vtable_rva = 0x186CF50; // M2DE_VT_I_EntityList

    struct offsets
    {
        static constexpr std::ptrdiff_t primary_count  = 0x18; // u32
        static constexpr std::ptrdiff_t overflow_begin = 0x20; // vector<{entity*, u32}> begin
        static constexpr std::ptrdiff_t overflow_end   = 0x28; // vector<{entity*, u32}> end
        static constexpr std::ptrdiff_t entity_array   = 0x38; // C_Entity*[6000]
    };

    inline constexpr std::uint32_t primary_entity_capacity = 6000; // 0x1770
    inline constexpr std::uint32_t overflow_entry_size = 16;

    // Every primary-vtable slot, verified against the engine reference.
    struct vtable_slots
    {
        static constexpr std::size_t deleting_dtor               = 0;
        static constexpr std::size_t add_entity                  = 1;
        static constexpr std::size_t remove_entity               = 2;
        static constexpr std::size_t update_entity_in_names_table = 3;
        static constexpr std::size_t remove_entity_from_names_table = 4;
        static constexpr std::size_t get_entity_count            = 5;
        static constexpr std::size_t get_entity_by_index         = 6;
        static constexpr std::size_t get_entity_by_guid          = 7;
        static constexpr std::size_t get_entity_by_name          = 8;
        static constexpr std::size_t get_actor_by_guid           = 9;
        static constexpr std::size_t process_event_to_listeners  = 10;
        static constexpr std::size_t register_listener           = 11;
        static constexpr std::size_t unregister_listener         = 12;
        static constexpr std::size_t add_actor_with_actions      = 13;
        static constexpr std::size_t remove_actor_with_actions   = 14;
        static constexpr std::size_t enum_actors_with_actions    = 15;
    };

    struct functions
    {
        static constexpr std::uintptr_t construct                  = 0x3D1490; // M2DE_C_EntityList_Constructor
        static constexpr std::uintptr_t set_instance               = 0x39C1E0; // M2DE_IEntityList_SetInstance
        static constexpr std::uintptr_t scalar_deleting_dtor       = 0x3D5890; // M2DE_C_EntityList_ScalarDeletingDestructor
        static constexpr std::uintptr_t destructor_core            = 0x3D3320; // M2DE_C_EntityList_DestructorCore
        static constexpr std::uintptr_t add_entity                 = 0x3D8E80; // M2DE_C_EntityList_AddEntity
        static constexpr std::uintptr_t remove_entity              = 0x3F6600; // M2DE_C_EntityList_RemoveEntity
        static constexpr std::uintptr_t update_entity_in_names_table = 0x3FBCA0; // M2DE_C_EntityList_UpdateEntityInNamesTable
        static constexpr std::uintptr_t remove_entity_from_names_table = 0x3F66F0; // M2DE_C_EntityList_RemoveEntityFromNamesTable
        static constexpr std::uintptr_t get_entity_count           = 0x3E9340; // M2DE_C_EntityList_GetEntityCount
        static constexpr std::uintptr_t get_entity_by_index        = 0x3E92B0; // M2DE_C_EntityList_GetEntityByIndex
        static constexpr std::uintptr_t get_entity_by_guid         = 0x3E92A0; // M2DE_C_EntityList_GetEntityByGuid
        static constexpr std::uintptr_t get_entity_by_name         = 0x3E92E0; // M2DE_C_EntityList_GetEntityByName
        static constexpr std::uintptr_t get_actor_by_guid          = 0x3E90C0; // M2DE_C_EntityList_GetActorByGuid
        static constexpr std::uintptr_t process_event_to_listeners = 0x3F4D60; // M2DE_C_EntityList_ProcessEventToListeners
        static constexpr std::uintptr_t register_listener          = 0x3F5890; // M2DE_C_EntityList_RegisterListener
        static constexpr std::uintptr_t unregister_listener        = 0x3FBAB0; // M2DE_C_EntityList_UnregisterListener
        static constexpr std::uintptr_t add_actor_with_actions     = 0x3D8C10; // M2DE_C_EntityList_AddActorWithActions
        static constexpr std::uintptr_t remove_actor_with_actions  = 0x3F6520; // M2DE_C_EntityList_RemoveActorWithActions
        static constexpr std::uintptr_t enum_actors_with_actions   = 0x3E1160; // M2DE_C_EntityList_EnumActorsWithActions
        static constexpr std::uintptr_t primary_insert_by_instance = 0x3D93F0; // M2DE_C_EntityList_PrimaryInsertByInstanceId
        static constexpr std::uintptr_t lookup_by_instance_id      = 0x3E1C90; // M2DE_C_EntityList_LookupByInstanceId
    };
}
