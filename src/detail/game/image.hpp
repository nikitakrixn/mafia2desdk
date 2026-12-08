#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace m2de::detail::game::image
{
    // `SizeOfImage` of the supported build. Every offset in this SDK is bound
    // to one executable, so a different image is rejected instead of being
    // read with foreign offsets.
    inline constexpr std::size_t supported_size = 0x3898000;

    struct Anchor
    {
        std::uintptr_t rva {};
        std::span<const std::uint8_t> bytes;
    };

    // Exact instruction bytes at known RVAs, taken from the DE database.
    std::span<const Anchor> supported_anchors() noexcept;
}
