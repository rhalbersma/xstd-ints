//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_select_result.hpp> // bit_select_result
#include <test/constexpr_check.hpp>            // XSTD_CONSTEXPR_CHECK
#include <boost/test/unit_test.hpp>            // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <concepts>                            // equality_comparable, same_as
#include <cstddef>                             // size_t
#include <type_traits>                         // is_aggregate_v, is_trivially_copyable_v

BOOST_AUTO_TEST_SUITE(Ints)
BOOST_AUTO_TEST_SUITE(Bit)
BOOST_AUTO_TEST_SUITE(BitSelectResult)

// Two counts and nothing else, so a caller names them, binds them or compares a whole result.
BOOST_AUTO_TEST_CASE(IsAnAggregateOfTwoCounts)
{
        static_assert(std::is_aggregate_v<xstd::bit_select_result>);
        static_assert(std::is_trivially_copyable_v<xstd::bit_select_result>);
        static_assert(std::equality_comparable<xstd::bit_select_result>);
        static_assert(std::same_as<decltype(xstd::bit_select_result::position), std::size_t>);
        static_assert(std::same_as<decltype(xstd::bit_select_result::missing), std::size_t>);
        BOOST_CHECK(true);
}

// Found is a position with nothing missing, and the two members bind in that order.
BOOST_AUTO_TEST_CASE(BindsPositionThenMissing)
{
        constexpr auto found           = xstd::bit_select_result{.position = 131UZ, .missing = 0UZ};
        auto const [position, missing] = found;
        BOOST_CHECK(position == 131UZ and missing == 0UZ);
        XSTD_CONSTEXPR_CHECK((found == xstd::bit_select_result{131UZ, 0UZ}));
        XSTD_CONSTEXPR_CHECK((found != xstd::bit_select_result{131UZ, 1UZ}));
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE_END()
