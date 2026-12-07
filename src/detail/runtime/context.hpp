#pragma once

#include <m2de/core/result.hpp>

#include "detail/runtime/module.hpp"

namespace m2de::detail::runtime
{
    struct Context
    {
        bool attached {};
        module::Info module;
    };

    Context& context() noexcept;
    Result initialize();
}
