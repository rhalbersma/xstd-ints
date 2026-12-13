//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TEST_BIT_SELECT_PROPERTIES_HPP
#define TEST_BIT_SELECT_PROPERTIES_HPP

#include <xstd/ints/bit/bit_expand.hpp>                         // bit_expand
#include <xstd/ints/bit/bit_rank_one.hpp>                       // bit_rank_one
#include <xstd/ints/bit/bit_rank_zero.hpp>                      // bit_rank_zero
#include <xstd/ints/bit/bit_select_one.hpp>                     // bit_select_one
#include <xstd/ints/bit/bit_select_zero.hpp>                    // bit_select_zero
#include <xstd/ints/bit/countr_zero.hpp>                        // countr_zero
#include <xstd/ints/bit/detail/intrinsic/block_select_one.hpp>  // IWYU pragma: keep; block_select_one, where PDEP is fast
#include <xstd/ints/bit/detail/intrinsic/block_select_zero.hpp> // IWYU pragma: keep; block_select_zero, where PDEP is fast
#include <xstd/ints/bit/detail/intrinsic/bmi2.hpp>              // IWYU pragma: keep; XSTD_INTS_HAS_FAST_BMI2, read only by the preprocessor
#include <xstd/ints/bit/detail/portable/block_select_one.hpp>   // block_select_one_by_broadword
#include <xstd/ints/bit/detail/portable/block_select_zero.hpp>  // block_select_zero_by_broadword
#include <xstd/ints/bit/popcount.hpp>                           // popcount
#include <test/bit/oracle.hpp>                                  // oracle_bit_select_one, oracle_bit_select_zero
#include <test/bit/shift_count.hpp>                             // shift_count_t
#include <bit>                                                  // popcount
#include <cstddef>                                              // size_t
#include <limits>                                               // numeric_limits
#include <ranges>                                               // iota
#include <utility>                                              // cmp_equal

// What selection owes rank, expansion and its oracle, shared by the unit tests and the fuzzer.
namespace test {

// Every rank of one block: the portable kernels find the one and the zero the oracles do.
[[nodiscard]] constexpr auto portable_select_holds(std::size_t x)
        -> bool
{
        constexpr auto digits = std::numeric_limits<std::size_t>::digits;
        auto const ones       = std::popcount(x);
        auto holds            = true;
        for (auto const k : std::views::iota(0, ones)) {
                holds = holds and std::cmp_equal(xstd::ints::detail::portable::block_select_one_by_broadword(x, static_cast<unsigned>(k)), oracle_bit_select_one(x, k));
        }
        for (auto const k : std::views::iota(0, digits - ones)) {
                holds = holds and std::cmp_equal(xstd::ints::detail::portable::block_select_zero_by_broadword(x, static_cast<unsigned>(k)), oracle_bit_select_zero(x, k));
        }
        return holds;
}

#ifdef XSTD_INTS_HAS_FAST_BMI2

// Every rank of one block: the instruction finds the one and the zero the portable kernels do.
[[nodiscard]] inline auto intrinsic_select_agrees(std::size_t x)
        -> bool
{
        constexpr auto digits = static_cast<unsigned>(std::numeric_limits<std::size_t>::digits);
        auto const ones       = static_cast<unsigned>(std::popcount(x));
        auto agrees           = true;
        for (auto const k : std::views::iota(0U, ones)) {
                agrees = agrees and xstd::ints::detail::intrinsic::block_select_one(x, k) == xstd::ints::detail::portable::block_select_one_by_broadword(x, k);
        }
        for (auto const k : std::views::iota(0U, digits - ones)) {
                agrees = agrees and xstd::ints::detail::intrinsic::block_select_zero(x, k) == xstd::ints::detail::portable::block_select_zero_by_broadword(x, k);
        }
        return agrees;
}

#endif

// The k-th one of x has exactly k ones below it, by rank, and is where expanding a lone k-th bit through x deposits it.
template<class T>
[[nodiscard]] constexpr auto selection_inverts_rank(T x, int k)
        -> bool
{
        using shift_count = shift_count_t<T>;
        auto const at     = xstd::bit_select_one(x, k);
        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
        auto const& found = static_cast<T>(T{1} << static_cast<shift_count>(at));
        auto const& below = static_cast<T>(found - T{1});
        auto const& lone  = static_cast<T>(T{1} << static_cast<shift_count>(k));
        return static_cast<T>(x & found) != T{0} and xstd::popcount(static_cast<T>(x & below)) == k and
               std::cmp_equal(xstd::bit_rank_one(x, static_cast<std::size_t>(at)), k) and xstd::countr_zero(xstd::bit_expand(lone, x)) == at;
}

// The k-th zero of x is the k-th one of its complement.
template<class T>
[[nodiscard]] constexpr auto zero_selection_mirrors_one(T x, int k)
        -> bool
{
        return xstd::bit_select_zero(x, k) == xstd::bit_select_one(static_cast<T>(~x), k);
}

// At rank k the public function agrees with its oracle and inverts rank.
template<class T>
[[nodiscard]] constexpr auto selection_holds(T x, int k)
        -> bool
{
        return xstd::bit_select_one(x, k) == oracle_bit_select_one(x, k) and selection_inverts_rank(x, k);
}

// At rank k the zero form agrees with its oracle and with the one form over the complement, and rank inverts it.
template<class T>
[[nodiscard]] constexpr auto zero_selection_holds(T x, int k)
        -> bool
{
        return xstd::bit_select_zero(x, k) == oracle_bit_select_zero(x, k) and zero_selection_mirrors_one(x, k) and
               std::cmp_equal(xstd::bit_rank_zero(x, static_cast<std::size_t>(xstd::bit_select_zero(x, k))), k);
}

} // namespace test

#endif // TEST_BIT_SELECT_PROPERTIES_HPP
