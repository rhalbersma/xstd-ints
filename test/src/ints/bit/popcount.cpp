//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/popcount.hpp>                     // popcount
#include <xstd/ints/concepts/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/cstdint.hpp>                          // XSTD_HAS_INT128, bit_int, bit_uint, uint128
#include <xstd/ints/limits.hpp>                           // numeric_limits
#include <test/bit/block_ranges.hpp>                      // block_splits, blocks_of
#include <test/bit/oracle.hpp>                            // oracle_popcount
#include <test/bit/sweep.hpp>                             // TEST_HAS_BIT_PRECISE_BIT, bit_precise_sweep_types, for_each_edge_value, for_each_sweep_value
#include <test/constexpr_check.hpp>                       // XSTD_CONSTEXPR_CHECK
#include <test/exact_width_types.hpp>                     // absl_unsigned_types, boost_unsigned_types, std_unsigned_types, xstd_unsigned_types
#include <boost/test/unit_test.hpp>                       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                                          // array
#include <bit>                                            // popcount
#include <concepts>                                       // same_as, unsigned_integral
#include <cstddef>                                        // size_t
#include <cstdint>                                        // uint64_t
#include <deque>                                          // deque
#include <span>                                           // span
#include <string>                                         // string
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

template<class R>
concept range_answers = requires (R const& blocks) { xstd::ranges::popcount(blocks); };

} // namespace

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(Popcount)

// Where <bit> answers, this IS <bit>: the overload forwards and must not drift from it.
BOOST_AUTO_TEST_CASE(AgreesWithStdWhereStdAnswers)
{
        XSTD_CONSTEXPR_CHECK(xstd::popcount(std::uint64_t{0}) == std::popcount(std::uint64_t{0}));
        XSTD_CONSTEXPR_CHECK(xstd::popcount(std::uint64_t{1}) == std::popcount(std::uint64_t{1}));
        XSTD_CONSTEXPR_CHECK(xstd::popcount(~std::uint64_t{0}) == std::popcount(~std::uint64_t{0}));
        XSTD_CONSTEXPR_CHECK(xstd::popcount(std::uint64_t{1} << 63U) == std::popcount(std::uint64_t{1} << 63U));
}

// Total across every width the library carries, the 128-bit classes included, which is where this reaches past <bit>.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheEndsOfEveryWidth, T, basis_unsigned_types)
{
        constexpr auto W = xstd::numeric_limits<T>::digits;
        static_assert(xstd::popcount(T{0}) == 0);
        static_assert(xstd::popcount(T{1}) == 1);
        static_assert(xstd::popcount(xstd::numeric_limits<T>::max()) == W);
        BOOST_CHECK(true);
}

// The block boundary, pinning each class's low half: read through the wrong accessor the halves come back swapped.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheWordBoundary, T, basis_unsigned_types)
{
        constexpr auto W = xstd::numeric_limits<T>::digits;
        if constexpr (W >= 128) {
                constexpr auto bit64 = static_cast<T>(T{1} << 64U);
                static_assert(xstd::popcount(bit64) == 1);
        }
        BOOST_CHECK(true);
}

// The constraint is what the body needs, asserted as an equality so it fails if it is wider or narrower than <bit>.
namespace {

template<class T>
concept xstd_answers = requires (T x) { xstd::popcount(x); };

template<class T>
concept std_answers = requires (T x) { std::popcount(x); };

#ifdef TEST_HAS_BIT_PRECISE_BIT
template<std::size_t N>
concept builtin_answers = requires (xstd::bit_uint<N> x) { xstd::popcount<N>(x); };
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
        static_assert(noexcept(xstd::popcount(T{1})) == xstd::nothrow_const_operators<T>);
        BOOST_CHECK(true);
}

#ifdef TEST_HAS_BIT_PRECISE_BIT
namespace {

template<class T>
[[nodiscard]] constexpr auto agrees_with_the_oracle()
        -> bool
{
        auto agrees = true;
        test::for_each_edge_value<T>([&](T x) -> void { agrees = agrees and xstd::popcount(x) == test::oracle_popcount(x); });
        return agrees;
}

} // namespace

// Each bit-precise width against a bit-at-a-time oracle: its edges at compile time, its full sweep at run time.
BOOST_AUTO_TEST_CASE_TEMPLATE(BitPreciseAgreesWithTheOracle, T, test::bit_precise_sweep_types)
{
        static_assert(agrees_with_the_oracle<T>());
        test::for_each_sweep_value<T>([](T x) -> void { BOOST_CHECK_EQUAL(xstd::popcount(x), test::oracle_popcount(x)); });
}

#endif

// Blocks in contiguous storage, of an unsigned integer type: the containers users keep words in, and no near-miss.
BOOST_AUTO_TEST_CASE(TheRangeConstraintIsContiguousUnsignedBlocks)
{
        static_assert(range_answers<std::uint64_t[16]>); // NOLINT(modernize-avoid-c-arrays)
        static_assert(range_answers<std::array<std::uint64_t, 16>>);
        static_assert(range_answers<std::vector<std::uint8_t>>);
        static_assert(range_answers<std::span<std::uint32_t const>>);
        // Bits already packed by the container, storage in pieces, signed words, and characters: none is a range of blocks.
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
