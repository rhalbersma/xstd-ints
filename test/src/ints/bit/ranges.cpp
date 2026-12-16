//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges.hpp> // every range form
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <array>                    // array
#include <cstddef>                  // ptrdiff_t, size_t
#include <cstdint>                  // uint64_t

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)

// The front door opens on every room behind it: each range form in the directory, declared through the umbrella.
BOOST_AUTO_TEST_CASE(ReExportsTheWholeDirectory)
{
        using blocks_type = std::array<std::uint64_t, 2>;
        static_assert(requires (blocks_type const& x, blocks_type& out, std::size_t k, std::ptrdiff_t s) {
                xstd::ranges::bit_ceil(x, out);
                xstd::ranges::bit_compress(x, x, out);
                xstd::ranges::bit_expand(x, x, out);
                xstd::ranges::bit_floor(x, out);
                xstd::ranges::bit_isolate_lowest_one(x, out);
                xstd::ranges::bit_rank_one(x, k);
                xstd::ranges::bit_rank_zero(x, k);
                xstd::ranges::bit_repeat(x, k, out);
                xstd::ranges::bit_reset_lowest_one(x, out);
                xstd::ranges::bit_reverse(x, out);
                xstd::ranges::bit_select_one(x, k);
                xstd::ranges::bit_select_zero(x, k);
                xstd::ranges::bit_width(x);
                xstd::ranges::byteswap(x, out);
                xstd::ranges::countl_one(x);
                xstd::ranges::countl_zero(x);
                xstd::ranges::countr_one(x);
                xstd::ranges::countr_zero(x);
                xstd::ranges::has_single_bit(x);
                xstd::ranges::popcount(x);
                xstd::ranges::rotl(x, s, out);
                xstd::ranges::rotr(x, s, out);
                xstd::ranges::shl(x, k, out);
                xstd::ranges::shr(x, k, out);
        });
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
