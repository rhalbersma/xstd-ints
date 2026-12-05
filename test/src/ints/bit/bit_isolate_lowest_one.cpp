//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_isolate_lowest_one.hpp>       // bit_isolate_lowest_one
#include <xstd/ints/concepts/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/cstdint.hpp>                          // XSTD_HAS_BIT_INT, XSTD_HAS_INT128, bit_int, bit_uint, int128, uint128
#include <xstd/ints/limits.hpp>                           // numeric_limits
#include <test/bit/block_ranges.hpp>                      // block_splits, blocks_of, joined
#include <test/bit/oracle.hpp>                            // oracle_bit_isolate_lowest_one
#include <test/bit/sweep.hpp>                             // bit_precise_sweep_types, for_each_edge_value_at, for_each_sweep_value, holds_at_every_position
#include <test/constexpr_check.hpp>                       // XSTD_CONSTEXPR_CHECK
#include <test/exact_width_types.hpp>                     // absl_unsigned_types, boost_unsigned_types, std_unsigned_types, xstd_unsigned_types
#include <boost/test/unit_test.hpp>                       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                                          // array
#include <cstdint>                                        // int32_t, uint64_t, uint8_t
#include <tuple>                                          // tuple_cat
#include <utility>                                        // declval, make_integer_sequence

namespace {

using basis_unsigned_types = decltype(std::tuple_cat(
        std::declval<test::std_unsigned_types>(), std::declval<test::xstd_unsigned_types>(),
        std::declval<test::boost_unsigned_types>(), std::declval<test::absl_unsigned_types>(),
        std::declval<test::bit_precise_sweep_types>()
));

template<class T>
concept xstd_answers = requires (T x) { xstd::bit_isolate_lowest_one(x); };

template<class T>
[[nodiscard]] constexpr auto agrees_at(int k)
        -> bool
{
        auto agrees = true;
        test::for_each_edge_value_at<T>(k, [&](T x) -> void { agrees = agrees and xstd::bit_isolate_lowest_one(x) == test::oracle_bit_isolate_lowest_one(x); });
        return agrees;
}

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(BitIsolateLowestOne)

// the lowest one of x on its own, the narrowest type included, where the arithmetic promotes to int.
BOOST_AUTO_TEST_CASE(AnExample)
{
        XSTD_CONSTEXPR_CHECK(xstd::bit_isolate_lowest_one(std::uint8_t{0b1011'0000U}) == std::uint8_t{0b0001'0000U});
        XSTD_CONSTEXPR_CHECK(xstd::bit_isolate_lowest_one(std::uint64_t{0b1011'0000U}) == std::uint64_t{0b0001'0000U});
}

// An unsigned integer type and nothing else, widened to the unsigned integers xstd knows.
BOOST_AUTO_TEST_CASE(TheConstraintIsUnsignedInteger)
{
        static_assert(xstd_answers<unsigned char>);
        static_assert(xstd_answers<std::uint64_t>);
        static_assert(not xstd_answers<bool>);
        static_assert(not xstd_answers<char8_t>);
        static_assert(not xstd_answers<std::int32_t>);
#ifdef XSTD_HAS_INT128
        static_assert(xstd_answers<xstd::uint128>);
        static_assert(not xstd_answers<xstd::int128>);
#endif
#ifdef XSTD_HAS_BIT_INT
        static_assert(xstd_answers<xstd::bit_uint<24>>);
        static_assert(not xstd_answers<xstd::bit_int<24>>);
#endif
        BOOST_CHECK(true);
}

// Unconditional where the operations cannot throw, and otherwise as conditional as the type's own operators.
BOOST_AUTO_TEST_CASE_TEMPLATE(NoexceptFollowsTheOperators, T, basis_unsigned_types)
{
        static_assert(noexcept(xstd::bit_isolate_lowest_one(T{1})) == xstd::nothrow_const_operators<T>);
        BOOST_CHECK(true);
}

// Zero stays zero, the lowest and the highest bit alone, and a value with every bit set, at every width.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheEndsOfEveryWidth, T, basis_unsigned_types)
{
        constexpr auto ones = xstd::numeric_limits<T>::max();
        constexpr auto top  = static_cast<T>(ones ^ static_cast<T>(ones >> 1U));
        static_assert(xstd::bit_isolate_lowest_one(T{0}) == T{0});
        static_assert(xstd::bit_isolate_lowest_one(T{1}) == T{1});
        static_assert(xstd::bit_isolate_lowest_one(top) == top);
        static_assert(xstd::bit_isolate_lowest_one(ones) == T{1});
        BOOST_CHECK(true);
}

// Each width against a bit-at-a-time oracle: its edges at compile time, every value or a sweep at run time.
BOOST_AUTO_TEST_CASE_TEMPLATE(AgreesWithTheOracle, T, basis_unsigned_types)
{
        static_assert(test::holds_at_every_position<agrees_at<T>>(std::make_integer_sequence<int, xstd::numeric_limits<T>::digits>{}));
        auto mismatches = 0UZ;
        test::for_each_sweep_value<T>([&](T x) -> void { mismatches += xstd::bit_isolate_lowest_one(x) == test::oracle_bit_isolate_lowest_one(x) ? 0UZ : 1UZ; });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

// A range of blocks answers as the one wide value its blocks make up, into another range and in place.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        auto mismatches  = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                auto apart        = blocks;
                xstd::bit_isolate_lowest_one(blocks, apart);
                auto in_place = blocks;
                xstd::bit_isolate_lowest_one(in_place, in_place);
                // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                auto const& expected = xstd::bit_isolate_lowest_one(x);
                mismatches += test::joined<wide_type>(apart) == expected ? 0UZ : 1UZ;
                mismatches += test::joined<wide_type>(in_place) == expected ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        auto empty = std::array<block_type, 0>{};
        xstd::bit_isolate_lowest_one(empty, empty);
        BOOST_CHECK(empty.empty());
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
