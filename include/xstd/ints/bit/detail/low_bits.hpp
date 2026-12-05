//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_LOW_BITS_HPP
#define XSTD_INTS_BIT_DETAIL_LOW_BITS_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/shift_count.hpp>             // shift_count_t
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cstddef>                                      // size_t

namespace xstd::ints::detail {

// The bits of x below position i, for every i up to the width, where a mask shifted by the full width is undefined.
template<unsigned_integer T>
[[nodiscard]] constexpr auto low_bits(T x, std::size_t i) noexcept(nothrow_const_operators<T>)
        -> T
{
        if (i == static_cast<std::size_t>(numeric_limits<T>::digits)) {
                return x;
        }
        using shift_count = shift_count_t<T>;
        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
        auto const& below = static_cast<T>(static_cast<T>(T{1} << static_cast<shift_count>(i)) - T{1});
        return static_cast<T>(x & below);
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_LOW_BITS_HPP
