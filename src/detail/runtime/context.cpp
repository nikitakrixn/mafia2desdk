#include "detail/runtime/context.hpp"

#include <cstdio>
#include <string>

#include "detail/game/globals.hpp"
#include "detail/game/image.hpp"

namespace
{
    std::string describe_image_mismatch(const m2de::detail::runtime::module::Info& info)
    {
        char buffer[160] {};
        std::snprintf(
            buffer,
            sizeof(buffer),
            "main module is not the supported Mafia II: Definitive Edition build "
            "(image size 0x%zX, expected 0x%zX)",
            info.size,
            m2de::detail::game::image::supported_size);

        return buffer;
    }
}

namespace m2de::detail::runtime
{
    Context& context() noexcept
    {
        static Context ctx {};
        return ctx;
    }

    Result initialize()
    {
        auto& ctx = context();
        if (ctx.attached)
            return Result::success();

        auto info = module::query_main_module();
        if (!info)
            return Result::failure("failed to query the main module");

        if (!module::is_supported_game_image(*info))
            return Result::failure(describe_image_mismatch(*info));

        ctx.attached = true;
        ctx.module = std::move(*info);
        return Result::success();
    }
}
