#include "detail/runtime/module.hpp"

#include <Windows.h>

#include "detail/game/image.hpp"

namespace
{
    std::optional<std::wstring> query_module_path(const HMODULE module) noexcept
    {
        // `GetModuleFileNameW` truncates and returns the buffer size when the
        // path does not fit, so grow the buffer until it does.
        std::wstring path(MAX_PATH, L'\0');

        for (;;)
        {
            const DWORD length = ::GetModuleFileNameW(
                module, path.data(), static_cast<DWORD>(path.size()));

            if (length == 0)
                return std::nullopt;

            if (static_cast<std::size_t>(length) < path.size())
            {
                path.resize(length);
                return path;
            }

            if (path.size() >= 0x8000)
                return std::nullopt;

            path.resize(path.size() * 2);
        }
    }

    bool contains_anchor(
        const std::uintptr_t base,
        const std::size_t image_size,
        const m2de::detail::game::image::Anchor& anchor) noexcept
    {
        const auto expected = anchor.bytes;
        if (anchor.rva > image_size || expected.size() > image_size - anchor.rva)
            return false;

        const auto* actual = reinterpret_cast<const std::uint8_t*>(base + anchor.rva);
        for (std::size_t index = 0; index < expected.size(); ++index)
        {
            if (actual[index] != expected[index])
                return false;
        }

        return true;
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
        if (dos->e_magic != IMAGE_DOS_SIGNATURE)
            return std::nullopt;

        // The NT header lives in the first page of every normal image; reject a
        // wild `e_lfanew` instead of dereferencing it.
        const auto nt_offset = static_cast<std::uintptr_t>(dos->e_lfanew);
        if (nt_offset < sizeof(IMAGE_DOS_HEADER) || nt_offset >= 0x1000)
            return std::nullopt;

        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + nt_offset);
        if (nt->Signature != IMAGE_NT_SIGNATURE)
            return std::nullopt;

        if (nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64)
            return std::nullopt;

        if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
            return std::nullopt;

        auto path = query_module_path(module);
        if (!path)
            return std::nullopt;

        Info info;
        info.base = base;
        info.size = nt->OptionalHeader.SizeOfImage;
        info.path = std::move(*path);
        return info;
    }

    bool is_supported_game_image(const Info& info) noexcept
    {
        if (info.base == 0 || info.size != game::image::supported_size)
            return false;

        for (const auto& anchor : game::image::supported_anchors())
        {
            if (!contains_anchor(info.base, info.size, anchor))
                return false;
        }

        return true;
    }
}
