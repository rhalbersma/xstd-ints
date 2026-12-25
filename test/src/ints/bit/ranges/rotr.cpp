//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/rotr.hpp> // ranges::rotr
#include <xstd/ints/bit/rotr.hpp>        // rotr
#include <xstd/ints/limits.hpp>          // numeric_limits
#include <test/bit/block_ranges.hpp>     // block_splits, blocks_of, joined
#include <test/bit/long_ranges.hpp>      // long_range_blocks, long_range_lengths, long_ranges_mismatches, vacated
#include <boost/test/unit_test.hpp>      // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                         // array
#include <cstddef>                       // ptrdiff_t
#include <cstdint>                       // uint64_t

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(Rotr)

// A range of blocks turns as the one wide value its blocks make up, by every kind of count, apart and in place.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        constexpr auto N = static_cast<int>(test::width<wide_type>);
        constexpr auto L = static_cast<int>(test::width<block_type>);
        auto mismatches  = 0UZ;
        test::for_each_edge_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                // None, within a block, whole blocks, across a boundary, the whole width and past it, each both ways.
                for (auto const s : {0, 1, L - 1, L, L + 1, N - 1, N, N + 1, (3 * N) + 5, -1, -L, -(L + 1), -(N - 1), -N, -((2 * N) + 3)}) {
                        auto apart = blocks;
                        xstd::ranges::rotr(blocks, static_cast<std::ptrdiff_t>(s), apart);
                        auto in_place = blocks;
                        xstd::ranges::rotr(in_place, static_cast<std::ptrdiff_t>(s), in_place);
                        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                        auto const& expected = xstd::rotr(x, s);
                        mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                        mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        // The most negative count reduces without overflow, as a whole number of turns does nothing.
        auto const ones = test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max());
        auto out        = ones;
        xstd::ranges::rotr(ones, PTRDIFF_MIN, out);
        BOOST_CHECK(out == ones);
}

// An empty range has nothing to turn, whatever the count.
BOOST_AUTO_TEST_CASE(AnEmptyRangeIsLeftAlone)
{
        auto none = std::array<std::uint64_t, 0>{};
        xstd::ranges::rotr(none, std::ptrdiff_t{5}, none);
        BOOST_CHECK(none.empty());
}

// A range too wide for any integer turns as its bits do one by one, whichever form its length and count select.
BOOST_AUTO_TEST_CASE_TEMPLATE(ALongRangeAgreesWithItsBitsMovedOneByOne, Block, test::long_range_blocks)
{
        constexpr auto move = [](auto const& in, std::ptrdiff_t s, auto&& out) -> void { xstd::ranges::rotr(in, s, out); };
        BOOST_CHECK_EQUAL((test::long_ranges_mismatches<test::vacated::wrapped, -1, Block>(move, test::long_range_lengths{})), 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
