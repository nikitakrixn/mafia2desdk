#pragma once

#include <cmath>

namespace m2de::math
{
    struct Vec3
    {
        float x {};
        float y {};
        float z {};

        bool is_finite() const noexcept
        {
            return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
        }
    };
}
