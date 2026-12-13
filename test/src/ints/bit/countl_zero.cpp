//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/countl_zero.hpp>                  // countl_zero
#include <xstd/ints/concepts/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/cstdint.hpp>                          // XSTD_HAS_INT128, bit_int, bit_uint, uint128
#include <xstd/ints/limits.hpp>                           // numeric_limits
#include <test/bit/block_ranges.hpp>                      // block_splits, blocks_of
#include <test/bit/oracle.hpp>                            // oracle_countl_zero
#include <test/bit/sweep.hpp>                             // TEST_HAS_BIT_PRECISE_BIT, bit_precise_sweep_types, for_each_edge_value, for_each_sweep_value
#include <test/constexpr_check.hpp>                       // XSTD_CONSTEXPR_CHECK
#include <test/exact_width_types.hpp>                     // absl_unsigned_types, boost_unsigned_types, std_unsigned_types, xstd_unsigned_types
#include <boost/test/unit_test.hpp>                       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <bit>                                            // countl_zero
#include <concepts>                                       // same_as, unsigned_integral
#include <cstddef>                                        // size_t
#include <cstdint>                                        // uint64_t
#include <span>                                           // span
#include <tuple>                                          // tuple_cat
#include <utility>                                        // cmp_equal, declval
#include <vector>                                         // vector

namespace {

// Every exact width, the unsigned bit-precise ones reaching <bit> where it takes them and a builtin where it does not.
using basis_unsigned_types = decltype(std::tuple_cat(
        std::declval<test::std_unsigned_types>(), std::declval<test::xstd_unsigned_types>(),
        std::declval<test::boost_unsigned_types>(), std::declval<test::absl_unsigned_types>(),
        std::declval<test::bit_precise_sweep_types>()
));

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(CountlZero)

// Where <bit> answers, this IS <bit>: the overload forwards and must not drift from it.
BOOST_AUTO_TEST_CASE(AgreesWithStdWhereStdAnswers)
{
        XSTD_CONSTEXPR_CHECK(xstd::countl_zero(std::uint64_t{0}) == std::countl_zero(std::uint64_t{0}));
        XSTD_CONSTEXPR_CHECK(xstd::countl_zero(std::uint64_t{1}) == std::countl_zero(std::uint64_t{1}));
        XSTD_CONSTEXPR_CHECK(xstd::countl_zero(~std::uint64_t{0}) == std::countl_zero(~std::uint64_t{0}));
        XSTD_CONSTEXPR_CHECK(xstd::countl_zero(std::uint64_t{1} << 63U) == std::countl_zero(std::uint64_t{1} << 63U));
}

// Total across every width the library carries, the 128-bit classes included, which is where this reaches past <bit>.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheEndsOfEveryWidth, T, basis_unsigned_types)
{
        constexpr auto W = xstd::numeric_limits<T>::digits;
        static_assert(xstd::countl_zero(T{0}) == W);
        static_assert(xstd::countl_zero(T{1}) == W - 1);
        static_assert(xstd::countl_zero(xstd::numeric_limits<T>::max()) == 0);
        BOOST_CHECK(true);
}

// The block boundary, pinning each class's low half: read through the wrong accessor the halves come back swapped.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheWordBoundary, T, basis_unsigned_types)
{
        constexpr auto W = xstd::numeric_limits<T>::digits;
        if constexpr (W >= 128) {
                constexpr auto bit64 = static_cast<T>(T{1} << 64U);
                static_assert(xstd::countl_zero(bit64) == W - 65);
        }
        BOOST_CHECK(true);
}

// The constraint is what the body needs, asserted as an equality so it fails if it is wider or narrower than <bit>.
namespace {

template<class T>
concept xstd_answers = requires (T x) { xstd::countl_zero(x); };

template<class T>
concept std_answers = requires (T x) { std::countl_zero(x); };

#ifdef TEST_HAS_BIT_PRECISE_BIT
template<std::size_t N>
concept builtin_answers = requires (xstd::bit_uint<N> x) { xstd::countl_zero<N>(x); };
#endif

} // namespace

BOOST_AUTO_TEST_CASE(TheConstraintIsTheBodys)
{
        static_assert(xstd_answers<bool> == std_answers<bool>);
        static_assert(xstd_answers<char8_t> == std_answers<char8_t>);
        static_assert(xstd_answers<char16_t> == std_answers<char16_t>);
        static_assert(xstd_answers<char32_t> == std_answers<char32_t>);
        static_assert(xstd_answers<unsigned char> == std_answers<unsigned char>);
        static_assert(xstd_answers<std::uint64_t> == std_answers<std::uint64_t>);

#ifdef XSTD_HAS_INT128
        // Not an equality at the widest width: <bit> takes xstd::uint128 on some legs only, xstd on every one.
        static_assert(xstd_answers<xstd::uint128>);
#endif

#ifdef TEST_HAS_BIT_PRECISE_BIT
        // Nor here: unsigned bit-precise widths have a basis whether or not <bit> takes them, and signed ones none.
        static_assert(xstd_answers<xstd::bit_uint<64>>);
        static_assert(xstd_answers<xstd::bit_uint<24>>);
        static_assert(not xstd_answers<xstd::bit_int<24>>);

        // And exactly one overload answers it: the builtin is reached only where <bit> refuses the width.
        static_assert(builtin_answers<64> != std_answers<xstd::bit_uint<64>>);
        static_assert(builtin_answers<24> != std_answers<xstd::bit_uint<24>>);
#endif

        // And those first four really are the gap std::unsigned_integral would have opened.
        static_assert(std::unsigned_integral<bool> and not std_answers<bool>);
        static_assert(std::unsigned_integral<char8_t> and not std_answers<char8_t>);
        static_assert(std::unsigned_integral<char16_t> and not std_answers<char16_t>);
        static_assert(std::unsigned_integral<char32_t> and not std_answers<char32_t>);
        BOOST_CHECK(true);
}

// Unconditional where the operations cannot throw, and otherwise as conditional as the type's own operators.
BOOST_AUTO_TEST_CASE_TEMPLATE(NoexceptFollowsTheOperators, T, basis_unsigned_types)
{
        static_assert(noexcept(xstd::countl_zero(T{1})) == xstd::nothrow_const_operators<T>);
        BOOST_CHECK(true);
}

#ifdef TEST_HAS_BIT_PRECISE_BIT
namespace {

template<class T>
[[nodiscard]] constexpr auto agrees_with_the_oracle()
        -> bool
{
        auto agrees = true;
        test::for_each_edge_value<T>([&](T x) -> void { agrees = agrees and xstd::countl_zero(x) == test::oracle_countl_zero(x); });
        return agrees;
}

} // namespace

// Each bit-precise width against a bit-at-a-time oracle: its edges at compile time, its full sweep at run time.
BOOST_AUTO_TEST_CASE_TEMPLATE(BitPreciseAgreesWithTheOracle, T, test::bit_precise_sweep_types)
{
        static_assert(agrees_with_the_oracle<T>());
        test::for_each_sweep_value<T>([](T x) -> void { BOOST_CHECK_EQUAL(xstd::countl_zero(x), test::oracle_countl_zero(x)); });
}

#endif

// A range of blocks answers as the one wide value its blocks make up, and an empty range as a value of no bits.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARangeOfBlocksAgreesWithTheWideValue, Split, test::block_splits)
{
        using wide_type  = Split::wide_type;
        using block_type = Split::block_type;
        static_assert(xstd::ranges::countl_zero(test::blocks_of<block_type>(xstd::numeric_limits<wide_type>::max())) == xstd::ranges::countl_zero(xstd::numeric_limits<wide_type>::max()));
        static_assert(xstd::ranges::countl_zero(test::blocks_of<block_type>(wide_type{1})) == xstd::ranges::countl_zero(wide_type{1}));
        static_assert(std::same_as<decltype(xstd::countl_zero(wide_type{1})), int>);
        static_assert(std::same_as<decltype(xstd::ranges::countl_zero(wide_type{1})), std::size_t>);
        static_assert(std::same_as<decltype(xstd::ranges::countl_zero(std::span<block_type const>())), std::size_t>);
        // The plain name takes one integer, as <bit>'s does, so a range of blocks reaches only the ranges overload.
        static_assert(not requires (std::span<block_type const> blocks) { xstd::countl_zero(blocks); });
        auto mismatches = 0UZ;
        test::for_each_sweep_value<wide_type>([&](wide_type x) -> void {
                auto const blocks = test::blocks_of<block_type>(x);
                mismatches += std::cmp_equal(xstd::ranges::countl_zero(x), xstd::countl_zero(x)) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_zero(blocks) == xstd::ranges::countl_zero(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_zero(std::vector<block_type>(blocks.begin(), blocks.end())) == xstd::ranges::countl_zero(x) ? 0UZ : 1UZ;
                mismatches += xstd::ranges::countl_zero(std::span<block_type const>(blocks)) == xstd::ranges::countl_zero(x) ? 0UZ : 1UZ;
        });
        BOOST_CHECK_EQUAL(mismatches, 0UZ);
        BOOST_CHECK(xstd::ranges::countl_zero(std::span<block_type const>()) == 0UZ);
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
