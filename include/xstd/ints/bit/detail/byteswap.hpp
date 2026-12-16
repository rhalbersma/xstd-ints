//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BYTESWAP_HPP
#define XSTD_INTS_BIT_DETAIL_BYTESWAP_HPP

#include <xstd/ints/bit/detail/mirror_blocks.hpp>       // mirror_blocks
#include <xstd/ints/bit/detail/std_swaps_bytes.hpp>     // std_swaps_bytes
#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/make_unsigned.hpp>           // make_unsigned_t
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <bit>                                          // byteswap
#include <cstddef>                                      // size_t

// [bit.byteswap] over every integer xstd knows whose width is a whole number of bytes.
namespace xstd {

template<class T>
        requires ints::detail::std_swaps_bytes<T>
[[nodiscard]] constexpr auto byteswap(T x) noexcept
        -> T
{
        return std::byteswap(x);
}

// Through the unsigned counterpart, each block's bytes mirrored as bit_reverse mirrors its bits.
template<integer T>
        requires (not ints::detail::std_swaps_bytes<T>) and (numeric_limits<make_unsigned_t<T>>::digits % numeric_limits<unsigned char>::digits == 0)
[[nodiscard]] constexpr auto byteswap(T x) noexcept(nothrow_const_operators<T> and nothrow_const_operators<make_unsigned_t<T>>)
        -> T
{
        return static_cast<T>(ints::detail::mirror_blocks(static_cast<make_unsigned_t<T>>(x), [](std::size_t block) noexcept -> std::size_t { return std::byteswap(block); }));
}

} // namespace xstd

#endif // XSTD_INTS_BIT_DETAIL_BYTESWAP_HPP
