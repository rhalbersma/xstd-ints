//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_ceil.hpp> // ranges::bit_ceil
#include <xstd/ints/bit/bit_ceil.hpp>        // bit_ceil
#include <test/bit/block_ranges.hpp>         // block_splits, blocks_of, joined
#include <test/bit/sweep.hpp>                // for_each_sweep_value
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK_EQUAL

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitCeil)

// A range of blocks rounds up as the one wide value its blocks make up, wherever the result fits, apart and in place.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        // Static: in a lambda, x86 MSVC passes an over-aligned constexpr local's bytes, not its address.
        static constexpr auto high = static_cast<unsigned>(test::width<wide_type> - 1UZ);
        static constexpr auto top  = static_cast<wide_type>(wide_type{1} << high);
        auto mismatches            = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                if (x > top) {
                        return;
                }
                auto const blocks = test::blocks_of<block_type>(x);
                auto apart        = blocks;
                xstd::ranges::bit_ceil(blocks, apart);
                auto in_place = blocks;
                xstd::ranges::bit_ceil(in_place, in_place);
                // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                auto const& expected = xstd::bit_ceil(x);
                mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
