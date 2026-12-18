//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/cstdint/int128.hpp>        // int128, uint128, XSTD_HAS_INT128
#include <xstd/ints/cstdlib/uabs.hpp>          // uabs
#include <xstd/ints/limits/numeric_limits.hpp> // numeric_limits
#include <cstdint>                             // int8_t, int32_t, uint32_t
#include <print>                               // println
#include <type_traits>                         // is_same_v

// The result is the unsigned counterpart of the type abs returns, so a type narrower than int is promoted first.
static_assert(std::is_same_v<decltype(xstd::uabs(std::int32_t{-1})), std::uint32_t>);
static_assert(std::is_same_v<decltype(xstd::uabs(short{-1})), unsigned int>);
static_assert(std::is_same_v<decltype(xstd::uabs(std::uint32_t{1})), std::uint32_t>);

#ifdef XSTD_HAS_INT128
// The magnitude of the minimum is one more than the maximum, which only the unsigned counterpart holds.
constexpr auto int128_max = xstd::numeric_limits<xstd::int128>::max();
constexpr auto int128_min = xstd::numeric_limits<xstd::int128>::min();
static_assert(xstd::uabs(int128_min) == static_cast<xstd::uint128>(int128_max) + xstd::uint128{1});
#endif

auto main() -> int
{
        // Total over the minimum, whose negation int32_t cannot hold and where abs has a precondition.
        constexpr auto int32_min = xstd::numeric_limits<std::int32_t>::min();
        std::println("uabs(int32_min)    = {}", xstd::uabs(int32_min));
        std::println("uabs(-7)           = {}", xstd::uabs(std::int32_t{-7}));
        std::println("uabs(int8_t{{-128}}) = {}", xstd::uabs(std::int8_t{-128}));
}
