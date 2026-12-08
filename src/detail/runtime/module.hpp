#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

namespace m2de::detail::runtime::module
{
    struct Info
    {
        std::uintptr_t base {};
        std::size_t size {};
        std::wstring path;
    };

    std::optional<Info> query_main_module() noexcept;

    // The SDK offsets are only valid for the DE image they were taken from.
    // The check is content based: `SizeOfImage` and the exact instruction bytes
    // at known RVAs must match the DE database. Names are not used, so a
    // renamed executable is still accepted and any other image is rejected.
    bool is_supported_game_image(const Info& info) noexcept;
}
