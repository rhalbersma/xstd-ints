//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_floor.hpp> // ranges::bit_floor
#include <xstd/ints/bit/bit_floor.hpp>        // bit_floor
#include <test/bit/block_ranges.hpp>          // block_splits, blocks_of, joined
#include <test/bit/sweep.hpp>                 // for_each_sweep_value
#include <boost/test/unit_test.hpp>           // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK_EQUAL

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitFloor)

// A range of blocks rounds down as the one wide value its blocks make up, into another range and in place.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        auto mismatches  = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                auto apart        = blocks;
                xstd::ranges::bit_floor(blocks, apart);
                auto in_place = blocks;
                xstd::ranges::bit_floor(in_place, in_place);
                // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                auto const& expected = xstd::bit_floor(x);
                mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
