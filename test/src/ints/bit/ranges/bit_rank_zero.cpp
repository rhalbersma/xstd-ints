//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_rank_zero.hpp>   // ranges::bit_rank_zero
#include <xstd/ints/bit/bit_rank_zero.hpp>          // bit_rank_zero
#include <xstd/ints/bit/bit_select_zero.hpp>        // bit_select_zero
#include <xstd/ints/bit/ranges/bit_select_zero.hpp> // ranges::bit_select_zero
#include <xstd/ints/bit/ranges/popcount.hpp>        // ranges::popcount
#include <xstd/ints/limits.hpp>                     // numeric_limits
#include <test/bit/block_ranges.hpp>                // block_splits, blocks_of
#include <test/bit/sweep.hpp>                       // bit_precise_sweep_types, for_each_sweep_value, width
#include <test/exact_width_types.hpp>               // absl_unsigned_types, boost_unsigned_types, std_unsigned_types, xstd_unsigned_types
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                                 // same_as
#include <cstddef>                                  // size_t
#include <ranges>                                   // iota
#include <span>                                     // span
#include <tuple>                                    // tuple_cat
#include <utility>                                  // cmp_equal, declval

namespace {

using rankable_types = decltype(std::tuple_cat(
        std::declval<test::std_unsigned_types>(), std::declval<test::xstd_unsigned_types>(),
        std::declval<test::boost_unsigned_types>(), std::declval<test::absl_unsigned_types>(),
        std::declval<test::bit_precise_sweep_types>()
));

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitRankZero)

// Rank undoes select: the zeros below the k-th zero are k, at every rank, in int and through ranges in size_t.
BOOST_AUTO_TEST_CASE_TEMPLATE(InvertsSelect, T, rankable_types)
{
        auto mismatches = 0UZ;
        test::for_each_sweep_value<T>([&](T x) -> void {
                for (auto const k : std::views::iota(0, xstd::numeric_limits<T>::digits - xstd::popcount(x))) {
                        mismatches += xstd::bit_rank_zero(x, xstd::bit_select_zero(x, k)) == k ? 0UZ : 1UZ;
                }
                for (auto const k : std::views::iota(0UZ, test::width<T> - xstd::ranges::popcount(x))) {
                        mismatches += xstd::ranges::bit_rank_zero(x, xstd::ranges::bit_select_zero(x, k)) == k ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

// A range of blocks ranks every position where the one wide value does, the end of the range included.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(std::same_as<decltype(xstd::ranges::bit_rank_zero(wide_type{1}, 0UZ)), std::size_t>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_rank_zero(std::span<block_type const>(), 0UZ)), std::size_t>);
        // The plain name takes one integer, so a range of blocks reaches only the ranges overload.
        static_assert(not requires (std::span<block_type const> blocks) { xstd::bit_rank_zero(blocks, 0); });
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                for (auto const i : std::views::iota(0UZ, test::width<wide_type> + 1UZ)) {
                        mismatches += std::cmp_equal(xstd::ranges::bit_rank_zero(x, i), xstd::bit_rank_zero(x, static_cast<int>(i))) ? 0UZ : 1UZ;
                        mismatches += xstd::ranges::bit_rank_zero(blocks, i) == xstd::ranges::bit_rank_zero(x, i) ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::ranges::bit_rank_zero(std::span<block_type const>(), 0UZ) == 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
