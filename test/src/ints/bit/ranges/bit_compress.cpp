//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_compress.hpp> // ranges::bit_compress
#include <xstd/ints/bit/bit_compress.hpp>        // bit_compress
#include <test/bit/block_ranges.hpp>             // block_splits, blocks_of, joined
#include <test/bit/sweep.hpp>                    // for_each_sweep_pair
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK_EQUAL

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitCompress)

// A range of blocks answers as the one wide value its blocks make up: apart, over the source and over the mask.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        auto mismatches  = 0UZ;
        test::for_each_sweep_pair<wide_type>([&](wide_type x, wide_type m) -> void {
                auto const src  = test::blocks_of<block_type>(x);
                auto const mask = test::blocks_of<block_type>(m);
                auto apart      = src;
                xstd::ranges::bit_compress(src, mask, apart);
                auto over_source = src;
                xstd::ranges::bit_compress(over_source, mask, over_source);
                auto over_mask = mask;
                xstd::ranges::bit_compress(src, over_mask, over_mask);
                // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                auto const& expected = xstd::bit_compress(x, m);
                mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(over_source) == expected ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(over_mask) == expected ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
