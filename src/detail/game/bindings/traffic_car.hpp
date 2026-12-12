#pragma once

#include <cstdint>

// DE C_TrafficCar : public I_TrafficBase binding.
namespace m2de::detail::game::bindings::traffic_car
{
    inline constexpr std::uintptr_t vtable_rva = 0x18D1EC8; // M2DE_VT_CTrafficCar

    struct functions
    {
        static constexpr std::uintptr_t construct                  = 0xC125B0; // M2DE_CTrafficCar_Construct
        static constexpr std::uintptr_t get_spawn_info_for_player  = 0xC3A100; // M2DE_CTrafficCar_GetSpawnInfoForPlayer
        static constexpr std::uintptr_t get_relation               = 0xC37F50; // M2DE_CTrafficCar_GetRelation
        static constexpr std::uintptr_t release_spawn_info_data    = 0xC4E140; // M2DE_CTrafficCar_ReleaseSpawnInfoData
        static constexpr std::uintptr_t spawn_quest                = 0xC56E50; // M2DE_CTrafficCar_SpawnQuest
        static constexpr std::uintptr_t update_ranges              = 0xC5ECE0; // M2DE_CTrafficCar_UpdateRanges
        static constexpr std::uintptr_t check_cars_for_quest       = 0xC215C0; // M2DE_CTrafficCar_CheckCarsForQuest
    };
}
