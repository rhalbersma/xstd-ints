//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_zero.hpp>   // bit_rank_zero
#include <xstd/ints/bit/bit_select_zero.hpp> // bit_select_zero
#include <xstd/ints/bit/popcount.hpp>        // ranges::popcount
#include <xstd/ints/cstdint.hpp>             // XSTD_HAS_BIT_INT, XSTD_HAS_INT128, bit_int, bit_uint, uint128
#include <xstd/ints/limits.hpp>              // numeric_limits
#include <test/bit/block_ranges.hpp>         // block_splits, blocks_of
#include <test/bit/oracle.hpp>               // oracle_bit_rank_zero
#include <test/bit/sweep.hpp>                // alternating_ones, bit_precise_sweep_types, for_each_edge_value_at, for_each_sweep_value, holds_at_every_position, width
#include <test/constexpr_check.hpp>          // XSTD_CONSTEXPR_CHECK
#include <test/exact_width_types.hpp>        // absl_unsigned_types, boost_unsigned_types, std_unsigned_types, xstd_unsigned_types
#include <boost/test/unit_test.hpp>          // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                             // array
#include <concepts>                          // same_as
#include <cstddef>                           // size_t
#include <cstdint>                           // SIZE_MAX, int32_t, uint32_t, uint64_t
#include <ranges>                            // iota
#include <span>                              // span
#include <tuple>                             // tuple_cat
#include <type_traits>                       // integral_constant
#include <utility>                           // declval, make_integer_sequence

namespace {

using rankable_types = decltype(std::tuple_cat(
        std::declval<test::std_unsigned_types>(), std::declval<test::xstd_unsigned_types>(),
        std::declval<test::boost_unsigned_types>(), std::declval<test::absl_unsigned_types>(),
        std::declval<test::bit_precise_sweep_types>()
));

template<class T>
concept xstd_answers = requires (T x) { xstd::bit_rank_zero(x, 0UZ); };

// Whether the call is a constant expression, asked as a template argument so that a refusal is false, not an error.
template<std::uint32_t X, std::size_t I>
concept ranks_as_a_constant = requires { typename std::integral_constant<std::size_t, xstd::bit_rank_zero(X, I)>; };

// Walking x one bit at a time, the count met before each position is the rank there, the width's included.
template<class T>
[[nodiscard]] constexpr auto ranks_every_position(T x)
        -> bool
{
        auto agrees = true;
        auto count  = 0UZ;
        auto rest   = x;
        for (auto const n : std::views::iota(0UZ, test::width<T>)) {
                agrees = agrees and xstd::bit_rank_zero(x, n) == count;
                count += static_cast<T>(rest & T{1}) == T{0} ? 1UZ : 0UZ;
                rest = static_cast<T>(rest >> 1U);
        }
        return agrees and xstd::bit_rank_zero(x, test::width<T>) == count;
}

template<class T>
[[nodiscard]] constexpr auto agrees_at(int k)
        -> bool
{
        auto agrees = true;
        test::for_each_edge_value_at<T>(k, [&](T x) -> void { agrees = agrees and ranks_every_position(x); });
        return agrees;
}

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(BitRankZero)

// The zeros strictly below each position, from none below bit 0 to all of them below the width.
BOOST_AUTO_TEST_CASE(AnExample)
{
        constexpr auto expected = std::array{0UZ, 1UZ, 1UZ, 1UZ, 2UZ, 3UZ, 3UZ, 4UZ, 4UZ};
        for (auto const i : std::views::iota(0UZ, expected.size())) {
                BOOST_CHECK_EQUAL(xstd::bit_rank_zero(std::uint8_t{0b1010'0110U}, i), expected[i]);
        }
        XSTD_CONSTEXPR_CHECK(xstd::bit_rank_zero(std::uint8_t{0b1010'0110U}, 5UZ) == expected[5]);
        XSTD_CONSTEXPR_CHECK(xstd::bit_rank_zero(std::uint8_t{0b1010'0110U}, 8UZ) == expected[8]);
}

// An unsigned integer type and nothing else, as <bit>'s functions ask, widened to the unsigned integers xstd knows.
BOOST_AUTO_TEST_CASE(TheConstraintIsUnsignedInteger)
{
        static_assert(xstd_answers<unsigned char>);
        static_assert(xstd_answers<std::uint64_t>);
#ifdef XSTD_HAS_INT128
        static_assert(xstd_answers<xstd::uint128>);
#endif
        static_assert(not xstd_answers<bool>);
        static_assert(not xstd_answers<char8_t>);
        static_assert(not xstd_answers<char32_t>);
        static_assert(not xstd_answers<std::int32_t>);
#ifdef XSTD_HAS_BIT_INT
        static_assert(xstd_answers<xstd::bit_uint<24>>);
        static_assert(not xstd_answers<xstd::bit_int<24>>);
#endif
        BOOST_CHECK(true);
}

// A narrow contract is not noexcept, whatever the type.
BOOST_AUTO_TEST_CASE_TEMPLATE(IsNotNoexcept, T, rankable_types)
{
        static_assert(not noexcept(xstd::bit_rank_zero(T{1}, 0UZ)));
        BOOST_CHECK(true);
}

// A std::size_t whatever the width, as the counting functions answer.
BOOST_AUTO_TEST_CASE_TEMPLATE(ReturnsASizeT, T, rankable_types)
{
        static_assert(std::same_as<decltype(xstd::bit_rank_zero(T{1}, 0UZ)), std::size_t>);
        BOOST_CHECK(true);
}

// A position past the width is no constant expression, with or without NDEBUG; the width itself is one.
BOOST_AUTO_TEST_CASE(APositionPastTheWidthIsNoConstant)
{
        static_assert(ranks_as_a_constant<0b1011'0100U, 0>);
        static_assert(ranks_as_a_constant<0b1011'0100U, 32>);
        static_assert(not ranks_as_a_constant<0b1011'0100U, 33>);
        static_assert(not ranks_as_a_constant<0b1011'0100U, SIZE_MAX>);
        BOOST_CHECK(true);
}

// Every bit counts at the width, where a mask shifted by the width is undefined, and across bit 64 none is lost.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheExtremeValues, T, rankable_types)
{
        constexpr auto N    = test::width<T>;
        constexpr auto ones = xstd::numeric_limits<T>::max();
        // Named, not written in the shift: on x86 MSVC the cast is a no-op and C4554 reads N - 1UZ as unparenthesized.
        constexpr auto high = static_cast<unsigned>(N - 1UZ);
        constexpr auto top  = static_cast<T>(T{1} << high);
        static_assert(xstd::bit_rank_zero(T{0}, N) == N);
        static_assert(xstd::bit_rank_zero(ones, N) == 0UZ);
        static_assert(xstd::bit_rank_zero(top, N - 1UZ) == N - 1UZ);
        static_assert(xstd::bit_rank_zero(top, N) == N - 1UZ);
        static_assert(xstd::bit_rank_zero(T{0}, 0UZ) == 0UZ);
        if constexpr (N > 64UZ) {
                constexpr auto straddle = static_cast<T>(static_cast<T>(T{1} << 63U) | static_cast<T>(T{1} << 64U));
                static_assert(xstd::bit_rank_zero(straddle, 64UZ) == 63UZ);
                static_assert(xstd::bit_rank_zero(straddle, 65UZ) == 63UZ);
        }
        BOOST_CHECK(true);
}

// Rank undoes select: the zeros below the k-th one are k, at every rank.
BOOST_AUTO_TEST_CASE_TEMPLATE(InvertsSelect, T, rankable_types)
{
        auto mismatches = 0UZ;
        test::for_each_sweep_value<T>([&](T x) -> void {
                for (auto const k : std::views::iota(0UZ, test::width<T> - xstd::ranges::popcount(x))) {
                        mismatches += xstd::bit_rank_zero(x, xstd::ranges::bit_select_zero(x, k)) == k ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

// Each width against a bit-at-a-time oracle: every position of its edges at compile time, of a sweep at run time.
BOOST_AUTO_TEST_CASE_TEMPLATE(AgreesWithTheOracle, T, rankable_types)
{
        static_assert(ranks_every_position(T{0}) and ranks_every_position(test::alternating_ones<T>()));
        static_assert(test::holds_at_every_position<agrees_at<T>>(std::make_integer_sequence<int, xstd::numeric_limits<T>::digits>{}));
        auto mismatches = 0UZ;
        test::for_each_sweep_value<T>([&](T x) -> void {
                for (auto const i : std::views::iota(0UZ, test::width<T> + 1UZ)) {
                        mismatches += xstd::bit_rank_zero(x, i) == test::oracle_bit_rank_zero(x, i) ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
}

// A range of blocks ranks every position where the one wide value does, the end of the range included.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(std::same_as<decltype(xstd::bit_rank_zero(std::span<block_type const>(), 0UZ)), std::size_t>);
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                for (auto const i : std::views::iota(0UZ, test::width<wide_type> + 1UZ)) {
                        mismatches += xstd::bit_rank_zero(blocks, i) == xstd::bit_rank_zero(x, i) ? 0UZ : 1UZ;
                }
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::bit_rank_zero(std::span<block_type const>(), 0UZ) == 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
