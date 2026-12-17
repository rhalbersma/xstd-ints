//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/cstdint.hpp>                   // XSTD_HAS_BIT_INT, bit_int, bit_uint
#include <xstd/ints/cstdlib.hpp>                   // complete arithmetic surface
#include <xstd/ints/limits.hpp>                    // numeric_limits
#include <xstd/ints/type_traits/make_unsigned.hpp> // make_unsigned_t
#include <test/boost_test_print_log_value.hpp>     // NOLINT(misc-include-cleaner): registers Boost.Test printers
#include <test/constexpr_check.hpp>                // XSTD_CONSTEXPR_CHECK_EQUAL, XSTD_CONSTEXPR_CHECK_EQUAL_IF
#include <test/exact_width_types.hpp>              // exact-width integer type lists, bit-precise type lists
#include <boost/test/unit_test.hpp>                // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE
#include <cstddef>                                 // byte
#include <limits>                                  // float_round_style
#include <tuple>                                   // tuple, tuple_size_v
#include <type_traits>                             // is_same_v

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(CStdLib)

// The front door opens on every room behind it: each function and the result type, reached through the umbrella alone.
BOOST_AUTO_TEST_CASE(ReExportsTheWholeDirectory)
{
        XSTD_CONSTEXPR_CHECK_EQUAL(xstd::sign(-7), -1);
        XSTD_CONSTEXPR_CHECK_EQUAL(xstd::abs(-7), 7);
        XSTD_CONSTEXPR_CHECK_EQUAL(xstd::uabs(-7), 7U);
        XSTD_CONSTEXPR_CHECK_EQUAL((xstd::div(-7, 2)), (xstd::div_result{-3, -1}));
        XSTD_CONSTEXPR_CHECK_EQUAL((xstd::div_euclid(-7, -2)), (xstd::div_result{4, 1}));
        XSTD_CONSTEXPR_CHECK_EQUAL((xstd::div_floor(-7, 2)), (xstd::div_result{-4, 1}));
        XSTD_CONSTEXPR_CHECK_EQUAL((xstd::div_ceil(7, 2)), (xstd::div_result{4, -1}));
}

// Named concepts, not bare requires-expressions: outside a template an invalid requirement is ill-formed, not false.
template<class T>
concept has_sign = requires (T x) { xstd::sign(x); };

template<class T>
concept has_abs = requires (T x) { xstd::abs(x); };

template<class T>
concept has_uabs = requires (T x) { xstd::uabs(x); };

template<class T>
concept has_div = requires (T x) { xstd::div(x, x); };

template<class T>
concept has_div_euclid = requires (T x) { xstd::div_euclid(x, x); };

template<class T>
concept has_div_floor = requires (T x) { xstd::div_floor(x, x); };

template<class T>
concept has_div_ceil = requires (T x) { xstd::div_ceil(x, x); };

// Integral types a user might pass for an integer: plain char is neither signed char nor unsigned char.
using integral_non_integer_types = std::tuple<char, char8_t, bool>;

// Integral, yet no integer: a character or a truth value has no sign, magnitude or quotient of its own.
BOOST_AUTO_TEST_CASE_TEMPLATE(TurnsAwayCharacterTypesAndBool, T, integral_non_integer_types)
{
        // Beside the neighbours each function takes, so the probes cannot be false for every type.
        static_assert(has_sign<signed char> and has_abs<signed char> and has_uabs<signed char>);
        static_assert(has_div<unsigned char> and has_div_euclid<unsigned char> and has_div_floor<unsigned char> and has_div_ceil<unsigned char>);

        static_assert(not has_sign<T>);
        static_assert(not has_abs<T>);
        static_assert(not has_uabs<T>);
        static_assert(not has_div<T>);
        static_assert(not has_div_euclid<T>);
        static_assert(not has_div_floor<T>);
        static_assert(not has_div_ceil<T>);

        BOOST_CHECK(true);
}

// An unscoped enumeration reaches std::abs through its promotion, a scoped one not at all; neither is an integer here.
using enumeration_types = std::tuple<std::float_round_style, std::byte>;

BOOST_AUTO_TEST_CASE_TEMPLATE(TurnsAwayEnumerations, T, enumeration_types)
{
        static_assert(not has_sign<T>);
        static_assert(not has_abs<T>);
        static_assert(not has_uabs<T>);
        static_assert(not has_div<T>);
        static_assert(not has_div_euclid<T>);
        static_assert(not has_div_floor<T>);
        static_assert(not has_div_ceil<T>);

        BOOST_CHECK(true);
}

// The magnitude takes the promoted type, as std::abs does; a quotient and remainder keep the operands' width.
BOOST_AUTO_TEST_CASE(PromotesMagnitudesButNotQuotients)
{
        static_assert(std::is_same_v<decltype(xstd::abs(short{-5})), int>);
        static_assert(std::is_same_v<decltype(xstd::uabs(short{-5})), unsigned int>);
        static_assert(std::is_same_v<decltype(xstd::div(short{-7}, short{2})), xstd::div_result<short>>);
        static_assert(std::is_same_v<decltype(xstd::div_euclid(short{-7}, short{2})), xstd::div_result<short>>);
        static_assert(std::is_same_v<decltype(xstd::div_floor(short{-7}, short{2})), xstd::div_result<short>>);
        static_assert(std::is_same_v<decltype(xstd::div_ceil(short{-7}, short{2})), xstd::div_result<short>>);

        BOOST_CHECK(true);
}

// Without negative values, truncated, floored and Euclidean division are the same operation.
BOOST_AUTO_TEST_CASE_TEMPLATE(UnsignedDivisionConventionsAgree, T, test::exact_width_unsigned_integer_types)
{
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{8}, T{3})), (xstd::div_euclid(T{8}, T{3})));
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{8}, T{3})), (xstd::div_floor(T{8}, T{3})));
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{1}, T{2})), (xstd::div_euclid(T{1}, T{2})));
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{1}, T{2})), (xstd::div_floor(T{1}, T{2})));

        using limits = xstd::numeric_limits<T>;
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(limits::max(), T{3})), (xstd::div_euclid(limits::max(), T{3})));
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(limits::max(), T{3})), (xstd::div_floor(limits::max(), T{3})));
}

// An exact division has no convention-dependent remainder, even for signed operands.
BOOST_AUTO_TEST_CASE_TEMPLATE(ExactDivisionConventionsAgree, T, test::exact_width_signed_integer_types)
{
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{-6}, T{3})), (xstd::div_euclid(T{-6}, T{3})));
        XSTD_CONSTEXPR_CHECK_EQUAL_IF(test::has_constexpr_division<T>, (xstd::div(T{-6}, T{3})), (xstd::div_floor(T{-6}, T{3})));
}

// The four divisions' postconditions over every pair a narrow width holds: the one place they can be swept whole.
#ifdef XSTD_HAS_BIT_INT

namespace {

// The identity reconstructed in int: div_floor(1, -2) gives -1, and -1 * -2 is 2, which _BitInt(2) cannot hold.
template<class T>
[[nodiscard]] auto reconstructs(T quotient, T denom, T remainder, T numer)
        -> bool
{
        return (static_cast<int>(quotient) * static_cast<int>(denom)) + static_cast<int>(remainder) == static_cast<int>(numer);
}

// Truncated: the quotient identity, the remainder bound, and the numerator's sign.
template<class T>
auto check_truncated(T numer, T denom)
        -> void
{
        auto const [quotient, remainder] = xstd::div(numer, denom);
        BOOST_CHECK(reconstructs(quotient, denom, remainder, numer));
        BOOST_CHECK(xstd::uabs(remainder) < xstd::uabs(denom));
        BOOST_CHECK(remainder == T(0) or xstd::sign(remainder) == xstd::sign(numer));
}

// Floored: the same identity and bound, and a nonzero remainder carrying the denominator's sign.
template<class T>
auto check_floored(T numer, T denom)
        -> void
{
        auto const [quotient, remainder] = xstd::div_floor(numer, denom);
        BOOST_CHECK(reconstructs(quotient, denom, remainder, numer));
        BOOST_CHECK(xstd::uabs(remainder) < xstd::uabs(denom));
        BOOST_CHECK(remainder == T(0) or xstd::sign(remainder) == xstd::sign(denom));
}

// Euclidean: the same identity and bound, and a remainder that is never negative.
template<class T>
auto check_euclidean(T numer, T denom)
        -> void
{
        auto const [quotient, remainder] = xstd::div_euclid(numer, denom);
        BOOST_CHECK(reconstructs(quotient, denom, remainder, numer));
        BOOST_CHECK(xstd::uabs(remainder) < xstd::uabs(denom));
        BOOST_CHECK(xstd::sign(remainder) >= 0);
}

// Ceiling: the identity modulo 2^N, one above the floored quotient where that leaves a remainder, the bound and sign.
template<class T>
auto check_ceiled(T numer, T denom)
        -> void
{
        auto const [quotient, remainder] = xstd::div_ceil(numer, denom);
        auto const floored               = xstd::div_floor(numer, denom);
        BOOST_CHECK(static_cast<T>((static_cast<int>(quotient) * static_cast<int>(denom)) + static_cast<int>(remainder)) == numer);
        BOOST_CHECK(static_cast<int>(quotient) == static_cast<int>(floored.quotient) + (floored.remainder == T(0) ? 0 : 1));
        if constexpr (xstd::numeric_limits<T>::is_signed) {
                BOOST_CHECK(xstd::uabs(remainder) < xstd::uabs(denom));
                BOOST_CHECK(remainder == T(0) or xstd::sign(remainder) == -xstd::sign(denom));
        } else {
                // The remainder is the modular negative of one in [0, denom), so its negation is the one bounded.
                BOOST_CHECK(static_cast<T>(T(0) - remainder) < denom);
        }
}

// Every ordered pair the type can hold, which only a width this narrow makes affordable.
template<class T>
auto sweep()
        -> void
{
        using limits  = xstd::numeric_limits<T>;
        auto const lo = static_cast<int>(limits::min());
        auto const hi = static_cast<int>(limits::max());
        for (auto n = lo; n <= hi; ++n) {
                for (auto d = lo; d <= hi; ++d) {
                        // The two the contract excludes, rather than the two it gets wrong.
                        if (d == 0 or (n == lo and d == -1)) {
                                continue;
                        }
                        check_truncated(T(n), T(d));
                        check_floored(T(n), T(d));
                        check_euclidean(T(n), T(d));
                        check_ceiled(T(n), T(d));
                }
        }
}

} // namespace

// What no other width affords: the postconditions over the complete value space, not a sample.
BOOST_AUTO_TEST_CASE(DivisionOverEveryPair)
{
        sweep<xstd::bit_uint<2>>();
        sweep<xstd::bit_uint<3>>();
        sweep<xstd::bit_uint<4>>();
        sweep<xstd::bit_int<2>>();
        sweep<xstd::bit_int<3>>();
        sweep<xstd::bit_int<4>>();
}

// And at every width in the list, the values a sweep of 256 bits could never reach.
BOOST_AUTO_TEST_CASE_TEMPLATE(SignedExtremes, T, test::bit_precise_signed_types)
{
        using limits = xstd::numeric_limits<T>;
        using U      = xstd::make_unsigned_t<T>;

        BOOST_CHECK(xstd::sign(limits::min()) == -1);
        BOOST_CHECK(xstd::sign(limits::max()) == +1);
        BOOST_CHECK(xstd::abs(static_cast<T>(limits::min() + T(1))) == limits::max());

        // The one magnitude no signed width holds, which is why the counterpart returns it.
        BOOST_CHECK(xstd::uabs(limits::min()) == static_cast<U>(limits::max()) + U(1));
}

// The unsigned extremes at every configured native width.
BOOST_AUTO_TEST_CASE_TEMPLATE(UnsignedExtremes, T, test::bit_precise_unsigned_types)
{
        using limits = xstd::numeric_limits<T>;

        BOOST_CHECK(xstd::sign(limits::min()) == 0);
        BOOST_CHECK(xstd::sign(limits::max()) == +1);
        // [c.math.abs]/2: no bit-precise unsigned type promotes, so abs refuses each, where uabs answers.
        static_assert(not has_abs<T>);
        BOOST_CHECK(xstd::uabs(limits::max()) == limits::max());
        BOOST_CHECK(xstd::div(limits::max(), limits::max()).quotient == T(1));
}

#else

// The lists are empty without the storage, and Boost.Test wants a case either way.
BOOST_AUTO_TEST_CASE(AbsentWithoutCompilerSupport)
{
        BOOST_CHECK(std::tuple_size_v<test::bit_precise_signed_types> == 0);
}

#endif // XSTD_HAS_BIT_INT

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
