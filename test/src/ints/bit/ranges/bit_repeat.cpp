//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/bit_repeat.hpp> // ranges::bit_repeat
#include <xstd/ints/bit/bit_repeat.hpp>        // bit_repeat
#include <test/bit/block_ranges.hpp>           // block_splits, blocks_of, joined
#include <boost/test/unit_test.hpp>            // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK_EQUAL
#include <cstddef>                             // size_t

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(BitRepeat)

// A range of blocks repeats as its wide value does, for periods inside a block, across blocks and past the width.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        constexpr auto N = static_cast<int>(test::width<wide_type>);
        constexpr auto L = static_cast<int>(test::width<block_type>);
        auto mismatches  = 0UZ;
        test::for_each_edge_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                for (auto const l : {1, 2, 3, L - 1, L, L + 1, (2 * L) - 3, N - 1, N, N + 7}) {
                        auto apart = blocks;
                        xstd::ranges::bit_repeat(blocks, static_cast<std::size_t>(l), apart);
                        auto in_place = blocks;
                        xstd::ranges::bit_repeat(in_place, static_cast<std::size_t>(l), in_place);
                        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                        auto const& expected = xstd::bit_repeat(x, l);
                        mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                        mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
