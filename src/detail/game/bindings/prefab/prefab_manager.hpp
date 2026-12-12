#pragma once

#include <cstdint>

// DE prefab::C_PrefabManager binding: process-wide prefab registry.
namespace m2de::detail::game::bindings::prefab
{
    struct prefab_manager
    {
        struct functions
        {
            static constexpr std::uintptr_t get_instance = 0x3AD8A0; // M2DE_prefab_C_PrefabManager_GetInstance
            static constexpr std::uintptr_t shutdown     = 0x3B9C20; // M2DE_prefab_C_PrefabManager_Shutdown
        };
    };
}
