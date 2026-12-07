#include "detail/runtime/module.hpp"

#include <Windows.h>

#include <algorithm>
#include <array>
#include <cwctype>

namespace
{
    std::wstring to_lower(std::wstring value)
    {
        std::transform(
            value.begin(),
            value.end(),
            value.begin(),
            [](wchar_t c)
            {
                return static_cast<wchar_t>(std::towlower(c));
            });

        return value;
    }
}

namespace m2de::detail::runtime::module
{
    std::optional<Info> query_main_module() noexcept
    {
        const HMODULE module = ::GetModuleHandleW(nullptr);
        if (!module)
            return std::nullopt;

        const auto base = reinterpret_cast<std::uintptr_t>(module);

        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        if (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE)
            return std::nullopt;

        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
        if (!nt || nt->Signature != IMAGE_NT_SIGNATURE)
            return std::nullopt;

        std::array<wchar_t, MAX_PATH> path_buffer {};
        const DWORD path_len = ::GetModuleFileNameW(module, path_buffer.data(), static_cast<DWORD>(path_buffer.size()));
        if (path_len == 0)
            return std::nullopt;

        std::wstring path(path_buffer.data(), path_len);

        const auto slash = path.find_last_of(L"\\/");
        std::wstring file_name = (slash == std::wstring::npos) ? path : path.substr(slash + 1);

        Info info;
        info.base = base;
        info.size = nt->OptionalHeader.SizeOfImage;
        info.path = std::move(path);
        info.file_name = std::move(file_name);
        return info;
    }

    bool looks_like_game_module(const Info& info) noexcept
    {
        const auto lower = to_lower(info.file_name);

        return lower.find(L"mafia ii") != std::wstring::npos
            || lower.find(L"mafiaii") != std::wstring::npos
            || lower.find(L"mafia2") != std::wstring::npos;
    }
}
