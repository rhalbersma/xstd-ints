//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_select_zero.hpp> // ranges::bit_select_zero
#include <xstd/ints/bit/bit_select_result.hpp>      // bit_select_result
#include <xstd/ints/bit/bit_select_zero.hpp>        // bit_select_zero
#include <test/bit/block_ranges.hpp>                // block_splits, blocks_of
#include <test/bit/sweep.hpp>                       // for_each_sweep_value, width
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                                 // same_as
#include <cstddef>                                  // size_t
#include <ranges>                                   // iota
#include <span>                                     // span
#include <utility>                                  // cmp_equal

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitSelectZero)

// A range of blocks finds every rank the wide value does, and past the last answers its bit count and shortfall.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(std::same_as<decltype(xstd::ranges::bit_select_zero(wide_type{1}, 0UZ)), std::size_t>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_select_zero(std::span<block_type const>(), 0UZ)), xstd::bit_select_result>);
        // The plain name takes one integer, so a range of blocks reaches only the ranges overload.
        static_assert(not requires (std::span<block_type const> blocks) { xstd::bit_select_zero(blocks, 0); });
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                auto const count  = test::width<wide_type> - xstd::ranges::popcount(x);
                for (auto const k : std::views::iota(0UZ, count)) {
                        mismatches += std::cmp_equal(xstd::ranges::bit_select_zero(x, k), xstd::bit_select_zero(x, static_cast<int>(k))) ? 0UZ : 1UZ;
                        mismatches += xstd::ranges::bit_select_zero(blocks, k) == xstd::bit_select_result{.position = xstd::ranges::bit_select_zero(x, k), .missing = 0UZ} ? 0UZ : 1UZ;
                }
                for (auto const past : {0UZ, 1UZ, 100UZ}) {
                        mismatches += xstd::ranges::bit_select_zero(blocks, count + past) == xstd::bit_select_result{.position = test::width<wide_type>, .missing = past + 1UZ} ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK((xstd::ranges::bit_select_zero(std::span<block_type const>(), 4UZ) == xstd::bit_select_result{.position = 0UZ, .missing = 5UZ}));
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
