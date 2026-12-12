#pragma once

#include <cstdint>

// DE free function returning the engine communicator object.
namespace m2de::detail::game::bindings
{
    struct communicator
    {
        struct functions
        {
            static constexpr std::uintptr_t get = 0x3AC3F0; // M2DE_GetCommunicator
        };
    };
}
