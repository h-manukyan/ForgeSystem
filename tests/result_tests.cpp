#include "forge/core/Result.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <variant>

using forge::core::Error;
using forge::core::ErrorType;
using forge::core::Result;

template <typename R>
concept ReadsTemporaryValue = requires { std::declval<R>().value(); };

template <typename R>
concept ReadsTemporaryError = requires { std::declval<R>().error(); };

static_assert(!ReadsTemporaryValue<Result<int>>);
static_assert(!ReadsTemporaryValue<const Result<int>>);
static_assert(!ReadsTemporaryError<Result<int>>);
static_assert(!ReadsTemporaryError<const Result<int>>);

template <typename Read>
bool throwsBadVariantAccess(Read read)
{
    try
    {
        read();
    }
    catch (const std::bad_variant_access&)
    {
        return true;
    }
    return false;
}

int main()
{
    const auto balance = Result<int>::success(0);
    const auto text = Result<std::string>::success("ready");
    const auto failure = Result<int>::failure(
        Error(ErrorType::InsufficientResource, "Requested 12 units, but only 10 are available."));

    if (!balance.hasValue() || balance.value() != 0 ||
        !text.hasValue() || text.value() != "ready")
    {
        std::cerr << "Expected successful integer and string results\n";
        return 1;
    }

    if (failure.hasValue() ||
        failure.error().getType() != ErrorType::InsufficientResource ||
        failure.error().getMessage() != "Requested 12 units, but only 10 are available.")
    {
        std::cerr << "Expected the original error type and message\n";
        return 1;
    }

    if (!throwsBadVariantAccess([&] { failure.value(); }) ||
        !throwsBadVariantAccess([&] { balance.error(); }))
    {
        std::cerr << "Expected inactive accessors to throw std::bad_variant_access\n";
        return 1;
    }

    auto original = Result<std::unique_ptr<int>>::success(std::make_unique<int>(7));
    const auto moved = std::move(original);
    if (!moved.hasValue() || !moved.value() || *moved.value() != 7)
    {
        std::cerr << "Expected the moved result to own the payload\n";
        return 1;
    }

    return 0;
}
