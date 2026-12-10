#pragma once

#include <cstdint>

// DE C_SystemInitDone binding.
namespace m2de::detail::game::bindings::startup::system_init_done
{
    struct functions
    {
        static constexpr std::uintptr_t create_interfaces = 0x3DD280; // M2DE_C_SystemInitDone::CreateInterfaces
    };
}
