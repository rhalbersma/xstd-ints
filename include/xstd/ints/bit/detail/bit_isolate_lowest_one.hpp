//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BIT_ISOLATE_LOWEST_ONE_HPP
#define XSTD_INTS_BIT_DETAIL_BIT_ISOLATE_LOWEST_ONE_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer

namespace xstd {

// The lowest one of x on its own, as BLSI computes it, and zero for zero: x & -x, with no minus on an unsigned type.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_isolate_lowest_one(T x) noexcept(nothrow_const_operators<T>)
        -> T
{
        return static_cast<T>(x & static_cast<T>(static_cast<T>(~x) + T{1}));
}

} // namespace xstd

#endif // XSTD_INTS_BIT_DETAIL_BIT_ISOLATE_LOWEST_ONE_HPP
