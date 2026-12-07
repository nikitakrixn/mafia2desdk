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
        std::wstring file_name;
    };

    std::optional<Info> query_main_module() noexcept;
    bool looks_like_game_module(const Info& info) noexcept;
}
