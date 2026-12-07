#pragma once

#include <string>
#include <utility>

namespace m2de
{
    class Result
    {
    public:
        static Result success() noexcept
        {
            return Result(true, {});
        }

        static Result failure(std::string message)
        {
            return Result(false, std::move(message));
        }

        explicit operator bool() const noexcept
        {
            return success_;
        }

        bool ok() const noexcept
        {
            return success_;
        }

        const std::string& message() const noexcept
        {
            return message_;
        }

    private:
        Result(bool success, std::string message) noexcept
            : success_(success), message_(std::move(message))
        {
        }

        bool success_ {};
        std::string message_;
    };
}
