//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/has_single_bit.hpp> // ranges::has_single_bit
#include <xstd/ints/bit/has_single_bit.hpp>        // has_single_bit
#include <xstd/ints/limits.hpp>                    // numeric_limits
#include <test/bit/block_ranges.hpp>               // block_splits, blocks_of
#include <test/bit/sweep.hpp>                      // for_each_sweep_value
#include <boost/test/unit_test.hpp>                // BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                                // same_as
#include <span>                                    // span
#include <vector>                                  // vector

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(HasSingleBit)

// A range of blocks answers as the one wide value its blocks make up, and an empty range as a value of no bits.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(xstd::ranges::has_single_bit(test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max())) == xstd::has_single_bit(xstd::numeric_limits<wide_type>::max()));
        static_assert(xstd::ranges::has_single_bit(test::blocks_of<block_type>(wide_type{1})) == xstd::has_single_bit(wide_type{1}));
        static_assert(std::same_as<decltype(xstd::ranges::has_single_bit(std::span<block_type const>())), bool>);
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                mismatches += xstd::ranges::has_single_bit(blocks) == xstd::has_single_bit(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::has_single_bit(std::vector<block_type>(blocks.begin(), blocks.end())) == xstd::has_single_bit(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::has_single_bit(std::span<block_type const>(blocks)) == xstd::has_single_bit(x) ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::ranges::has_single_bit(std::span<block_type const>()) == false);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
