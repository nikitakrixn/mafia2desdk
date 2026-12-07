#include "detail/runtime/context.hpp"

#include "detail/game/globals.hpp"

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
            return Result::failure("failed to query main module");

        if (!module::looks_like_game_module(*info))
            return Result::failure("current process does not look like Mafia II: Definitive Edition");

        if (info->size < game::globals::minimum_required_image_size)
            return Result::failure("main module image is smaller than expected for Mafia II: DE");

        ctx.attached = true;
        ctx.module = std::move(*info);
        return Result::success();
    }
}
