#pragma once

#include <type_traits>
#include <utility>
#include <variant>

#include "Error.h"

namespace forge::core
{
    template <typename T>
    class Result
    {
        static_assert(!std::is_same_v<std::remove_cv_t<T>, Error>,
                      "Result payload must be distinct from Error");

    public:
        static Result success(T value)
        {
            return Result(std::in_place_type<T>, std::move(value));
        }

        static Result failure(Error error)
        {
            return Result(std::in_place_type<Error>, std::move(error));
        }

        Result(const Result&) = default;
        Result(Result&&) = default;

        bool hasValue() const noexcept
        {
            return std::holds_alternative<T>(storage_);
        }

        T& value() & { return std::get<T>(storage_); }
        const T& value() const & { return std::get<T>(storage_); }
        const T& value() const && = delete;

        const Error& error() const & { return std::get<Error>(storage_); }
        const Error& error() const && = delete;

    private:
        template <typename Alternative>
        Result(std::in_place_type_t<Alternative> tag, Alternative&& data)
            : storage_(tag, std::forward<Alternative>(data))
        {
        }

        std::variant<T, Error> storage_;
    };
}
