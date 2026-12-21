//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/shr.hpp>   // ranges::shr
#include <xstd/ints/bit/detail/shift.hpp> // IWYU pragma: keep; shift, shift_direction, where the standard library ships std::shr
#include <xstd/ints/bit/shr.hpp>          // shr
#include <xstd/ints/cstdint.hpp>          // XSTD_HAS_INT128, uint128
#include <xstd/ints/limits.hpp>           // numeric_limits
#include <test/bit/block_ranges.hpp>      // block_splits, blocks_of, joined
#include <test/bit/sweep.hpp>             // for_each_edge_value
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                          // array
#include <bit>                            // IWYU pragma: keep; shr, where the standard library ships it
#include <cstdint>                        // uint32_t
#include <span>                           // span

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(Shr)

// A range of blocks shifts as the one wide value its blocks make up, by every kind of count, apart, in place and through a span.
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
                        xstd::ranges::shr(blocks, static_cast<int>(s), apart);
                        auto in_place = blocks;
                        xstd::ranges::shr(in_place, static_cast<int>(s), in_place);
                        // Through spans of dynamic extent too, which no type fixes the length of.
                        auto spanned    = blocks;
                        auto const view = std::span<block_type>(spanned);
                        xstd::ranges::shr(view, static_cast<int>(s), view);
                        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                        auto const& expected = xstd::shr(x, s);
                        mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                        mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
                        mismatches += test::joined<wide_type>(spanned) == expected ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        // A count no int holds, and one of a type narrower than the range is wide.
        auto out = test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max());
        xstd::ranges::shr(out, PTRDIFF_MIN, out);
        BOOST_CHECK(test::joined<wide_type>(out) == wide_type{0});
}

// A count of a type wider than std::size_t is capped as any other: past the width leaves zero, and a small one moves.
BOOST_AUTO_TEST_CASE(ACountWiderThanSizeTIsCapped)
{
#ifdef XSTD_HAS_INT128
        constexpr auto blocks = std::array<std::uint32_t, 2>{0x8000'0001U, 0x8000'0001U};
        auto out              = blocks;
        xstd::ranges::shr(blocks, xstd::uint128{1} << 100U, out);
        BOOST_CHECK(out[0] == 0U and out[1] == 0U);
        xstd::ranges::shr(blocks, xstd::uint128{4}, out);
        auto expected = blocks;
        xstd::ranges::shr(blocks, 4, expected);
        BOOST_CHECK(out == expected);
#else
        BOOST_CHECK(true);
#endif
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
