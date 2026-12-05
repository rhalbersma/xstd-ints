//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/concepts/block_range.hpp> // block_range
#include <xstd/ints/cstdint.hpp>              // XSTD_HAS_INT128, uint128
#include <test/exact_width_types.hpp>         // std_unsigned_types
#include <boost/test/unit_test.hpp>           // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <array>                              // array
#include <bitset>                             // bitset
#include <cstddef>                            // byte
#include <cstdint>                            // int64_t, uint32_t, uint64_t
#include <deque>                              // deque
#include <span>                               // span
#include <string>                             // string
#include <vector>                             // vector

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Concepts)
BOOST_AUTO_TEST_SUITE(BlockRange)

// The containers users keep words in, owning or viewing, with mutable or const blocks.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheContainersOfUnsignedWordsAreRanges, T, test::std_unsigned_types)
{
        static_assert(xstd::block_range<T[4]>); // NOLINT(modernize-avoid-c-arrays)
        static_assert(xstd::block_range<std::array<T, 4>>);
        static_assert(xstd::block_range<std::array<T, 4> const>);
        static_assert(xstd::block_range<std::vector<T>>);
        static_assert(xstd::block_range<std::span<T>>);
        static_assert(xstd::block_range<std::span<T const>>);
        static_assert(xstd::block_range<std::span<T const, 4>>);
        BOOST_CHECK(true);
}

#ifdef XSTD_HAS_INT128

BOOST_AUTO_TEST_CASE(The128BitBlocksAreRanges)
{
        static_assert(xstd::block_range<std::array<xstd::uint128, 2>>);
        static_assert(xstd::block_range<std::span<xstd::uint128 const>>);
        BOOST_CHECK(true);
}

#endif

// Bits already packed by the container, storage in pieces, signed words, bytes and characters: none holds blocks.
BOOST_AUTO_TEST_CASE(TheNearMissesAreNotRanges)
{
        static_assert(not xstd::block_range<std::vector<bool>>);
        static_assert(not xstd::block_range<std::bitset<64>>);
        static_assert(not xstd::block_range<std::deque<std::uint64_t>>);
        static_assert(not xstd::block_range<std::array<std::int64_t, 4>>);
        static_assert(not xstd::block_range<std::vector<std::byte>>);
        static_assert(not xstd::block_range<std::string>);
        BOOST_CHECK(true);
}

// A span over device registers asks for every access, where the overloads read each block once and merge.
BOOST_AUTO_TEST_CASE(VolatileBlocksAreRefused)
{
        static_assert(not xstd::block_range<std::span<std::uint32_t volatile>>);
        static_assert(not xstd::block_range<std::span<std::uint32_t const volatile>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
