//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/ranges/popcount.hpp> // ranges::popcount
#include <xstd/ints/bit/popcount.hpp>        // popcount
#include <xstd/ints/limits.hpp>              // numeric_limits
#include <test/bit/block_ranges.hpp>         // block_splits, blocks_of
#include <test/bit/sweep.hpp>                // for_each_sweep_value
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                             // array
#include <concepts>                          // same_as
#include <cstddef>                           // size_t
#include <cstdint>                           // uint64_t
#include <deque>                             // deque
#include <span>                              // span
#include <string>                            // string
#include <utility>                           // cmp_equal
#include <vector>                            // vector

namespace {

template<class R>
concept range_answers = requires (R const& blocks) { xstd::ranges::popcount(blocks); };

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Ranges)
BOOST_AUTO_TEST_SUITE(Popcount)

// Blocks in contiguous storage, of an unsigned integer type: the containers users keep words in, and no near-miss.
BOOST_AUTO_TEST_CASE(TheRangeConstraintIsContiguousUnsignedBlocks)
{
        static_assert(range_answers<std::uint64_t[16]>); // NOLINT(modernize-avoid-c-arrays)
        static_assert(range_answers<std::array<std::uint64_t, 16>>);
        static_assert(range_answers<std::vector<std::uint8_t>>);
        static_assert(range_answers<std::span<std::uint32_t const>>);
        // Bits packed by the container, storage in pieces, signed words, and characters: none is a range of blocks.
        static_assert(not range_answers<std::vector<bool>>);
        static_assert(not range_answers<std::deque<std::uint64_t>>);
        static_assert(not range_answers<std::array<std::int64_t, 4>>);
        static_assert(not range_answers<std::string>);
        // Device registers, whose every access volatile asks for, where the overload reads each block once.
        static_assert(not range_answers<std::span<std::uint32_t volatile>>);
        BOOST_CHECK(true);
}

// A range of blocks answers as the one wide value its blocks make up, and an empty range as a value of no bits.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(xstd::ranges::popcount(test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max())) == xstd::ranges::popcount(xstd::numeric_limits<wide_type>::max()));
        static_assert(xstd::ranges::popcount(test::blocks_of<block_type>(wide_type{1})) == xstd::ranges::popcount(wide_type{1}));
        static_assert(std::same_as<decltype(xstd::popcount(wide_type{1})), int>);
        static_assert(std::same_as<decltype(xstd::ranges::popcount(wide_type{1})), std::size_t>);
        static_assert(std::same_as<decltype(xstd::ranges::popcount(std::span<block_type const>())), std::size_t>);
        // The plain name takes one integer, as <bit>'s does, so a range of blocks reaches only the ranges overload.
        static_assert(not requires (std::span<block_type const> blocks) { xstd::popcount(blocks); });
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                mismatches += std::cmp_equal(xstd::ranges::popcount(x), xstd::popcount(x)) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::popcount(blocks) == xstd::ranges::popcount(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::popcount(std::vector<block_type>(blocks.begin(), blocks.end())) == xstd::ranges::popcount(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::popcount(std::span<block_type const>(blocks)) == xstd::ranges::popcount(x) ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::ranges::popcount(std::span<block_type const>()) == 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
