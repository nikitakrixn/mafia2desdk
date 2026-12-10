#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace m2de
{
    // Read-only view of the engine's parsed command line (C_CommandLine).
    //
    // WinMain parses the raw command line once, hands the object to
    // C_InitDone, and the GlobalCmdLine init step publishes it. This wrapper
    // only ever calls the engine's own accessors - it never parses or
    // rewrites the command line itself.
    class CommandLine
    {
    public:
        // Index of `name`, compared case-insensitively by the engine, or
        // std::nullopt when the game is not attached or the switch is absent.
        std::optional<std::int64_t> find(const char* name) const noexcept;

        // Number of parameters of the switch at `index`; 0 when out of range.
        std::int64_t parameter_count(std::int64_t index) const noexcept;

        // Parameter `which` of the switch at `index`, or an empty view when
        // the switch or the parameter is out of range. The view points into
        // the game image and stays valid for the lifetime of the process.
        std::string_view parameter(std::int64_t index, std::int32_t which = 0) const noexcept;

        // True when the engine's command line object could be located.
        bool valid() const noexcept;
    };
}
