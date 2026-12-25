//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/countl_one.hpp> // ranges::countl_one
#include <xstd/ints/bit/countl_one.hpp>        // countl_one
#include <xstd/ints/limits.hpp>                // numeric_limits
#include <test/bit/block_ranges.hpp>           // block_splits, blocks_of
#include <test/bit/sweep.hpp>                  // for_each_sweep_value
#include <boost/test/unit_test.hpp>            // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                            // same_as
#include <cstddef>                             // size_t
#include <cstdint>                             // uint64_t
#include <ranges>                              // views::iota
#include <span>                                // span
#include <utility>                             // cmp_equal
#include <vector>                              // vector

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(CountlOne)

// A range of blocks answers as the one wide value its blocks make up, and an empty range as a value of no bits.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(xstd::ranges::countl_one(test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max())) == xstd::ranges::countl_one(xstd::numeric_limits<wide_type>::max()));
        static_assert(xstd::ranges::countl_one(test::blocks_of<block_type>(wide_type{1})) == xstd::ranges::countl_one(wide_type{1}));
        static_assert(std::same_as<decltype(xstd::countl_one(wide_type{1})), int>);
        static_assert(std::same_as<decltype(xstd::ranges::countl_one(wide_type{1})), std::size_t>);
        static_assert(std::same_as<decltype(xstd::ranges::countl_one(std::span<block_type const>())), std::size_t>);
        // The plain name takes one integer, as <bit>'s does, so a range of blocks reaches only the ranges overload.
        static_assert(not requires (std::span<block_type const> blocks) { xstd::countl_one(blocks); });
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                mismatches += std::cmp_equal(xstd::ranges::countl_one(x), xstd::countl_one(x)) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_one(blocks) == xstd::ranges::countl_one(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_one(std::vector<block_type>(blocks.begin(), blocks.end())) == xstd::ranges::countl_one(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_one(std::span<block_type const>(blocks)) == xstd::ranges::countl_one(x) ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::ranges::countl_one(std::span<block_type const>()) == 0UZ);
}

// One odd bit in every block of every length across several groups of blocks, and none at all.
BOOST_AUTO_TEST_CASE(EveryLengthFindsItsOneOddBit)
{
        auto mismatches = 0UZ;
        for (auto const n : std::views::iota(0UZ, 51UZ)) {
                auto blocks = std::vector<std::uint64_t>(n, xstd::numeric_limits<std::uint64_t>::max());
                mismatches += xstd::ranges::countl_one(blocks) == n * 64UZ ? 0UZ : 1UZ;
                for (auto const i : std::views::iota(0UZ, n)) {
                        auto const bit = (i * 7UZ) % 64UZ;
                        auto const at  = (i * 64UZ) + bit;
                        blocks[i] ^= std::uint64_t{1} << bit;
                        mismatches += xstd::ranges::countl_one(blocks) == (n * 64UZ) - 1UZ - at ? 0UZ : 1UZ;
                        blocks[i] ^= std::uint64_t{1} << bit;
                }
        }
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
