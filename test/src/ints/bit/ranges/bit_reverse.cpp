//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_reverse.hpp> // ranges::bit_reverse
#include <xstd/ints/bit/bit_reverse.hpp>        // bit_reverse
#include <test/bit/block_ranges.hpp>            // block_splits, blocks_of, joined
#include <test/bit/sweep.hpp>                   // for_each_sweep_value
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                                // array
#include <cstdint>                              // uint16_t, uint64_t
#include <ranges>                               // views::iota
#include <vector>                               // vector

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitReverse)

// A range of blocks reverses as the one wide value its blocks make up, into another range and in place.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        auto mismatches  = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                auto apart        = blocks;
                xstd::ranges::bit_reverse(blocks, apart);
                auto in_place = blocks;
                xstd::ranges::bit_reverse(in_place, in_place);
                mismatches += test::joined<wide_type>(apart) == xstd::bit_reverse(x) ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(in_place) == xstd::bit_reverse(x) ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

// An odd number of blocks has a middle one, which stays in its place and is mirrored there.
BOOST_AUTO_TEST_CASE(AnOddNumberOfBlocksMirrorsItsMiddleInPlace)
{
        constexpr auto blocks = std::array<std::uint16_t, 3>{0x0123U, 0x4567U, 0x89abU};
        auto apart            = blocks;
        xstd::ranges::bit_reverse(blocks, apart);
        auto in_place = blocks;
        xstd::ranges::bit_reverse(in_place, in_place);
        BOOST_CHECK(in_place == apart);
        BOOST_CHECK(apart[1] == xstd::bit_reverse(blocks[1]));
        BOOST_CHECK(apart[0] == xstd::bit_reverse(blocks[2]) and apart[2] == xstd::bit_reverse(blocks[0]));
}

// Every length across several groups of blocks, in place, against the definition block by block.
BOOST_AUTO_TEST_CASE(EveryLengthMirrorsInPlace)
{
        auto mismatches = 0UZ;
        for (auto const n : std::views::iota(0UZ, 41UZ)) {
                auto blocks = std::vector<std::uint64_t>(n);
                for (auto const i : std::views::iota(0UZ, n)) {
                        blocks[i] = (i + 1UZ) * 0x9e3779b97f4a7c15U;
                }
                auto in_place = blocks;
                xstd::ranges::bit_reverse(in_place, in_place);
                for (auto const i : std::views::iota(0UZ, n)) {
                        mismatches += in_place[i] == xstd::bit_reverse(blocks[n - 1UZ - i]) ? 0UZ : 1UZ;
                }
        }
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
