//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_DETAIL_COUNTL_ZERO_HPP
#define XSTD_INTS_DETAIL_COUNTL_ZERO_HPP

#include <xstd/ints/detail/bit_int.hpp>                 // XSTD_HAS_BIT_INT, bit_uint
#include <xstd/ints/detail/block_width.hpp>             // block_width
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/shift_count.hpp>             // shift_count_t
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // bit_width, countl_zero
#include <cstddef>                                      // size_t

// One overload set: <bit> where it takes the type, a builtin for bit-precise widths it refuses, blocks for the rest.
namespace xstd {

// Constrained on the call, so constraint and body cannot drift: std::unsigned_integral admits what <bit> refuses.
template<class T>
        requires requires (T x) { std::countl_zero(x); }
[[nodiscard]] constexpr auto countl_zero(T x) noexcept
        -> std::size_t
{
        return static_cast<std::size_t>(std::countl_zero(x));
}

#ifdef XSTD_HAS_BIT_INT
#if __has_builtin(__builtin_clzg)

// Where <bit> refuses unsigned _BitInt(N), as libstdc++ does, the builtin's second argument answers zero.
template<std::size_t N>
        requires (not requires (bit_uint<N> x) { std::countl_zero(x); })
[[nodiscard]] constexpr auto countl_zero(bit_uint<N> x) noexcept
        -> std::size_t
{
        return static_cast<std::size_t>(__builtin_clzg(x, static_cast<int>(N)));
}

#endif
#endif

// The highest block holding a one decides, its leading zeros counted down from the top of the width.
template<unsigned_integer T>
        requires (not requires (T x) { std::countl_zero(x); })
[[nodiscard]] constexpr auto countl_zero(T x) noexcept(nothrow_const_operators<T>)
        -> std::size_t
{
        using shift_count = ints::detail::shift_count_t<T>;
        constexpr auto N  = static_cast<std::size_t>(numeric_limits<T>::digits);
        constexpr auto L  = ints::detail::block_width;
        constexpr auto K  = (N + L - 1UZ) / L;
        for (auto i = K - 1UZ; i < K; --i) {
                auto const block = static_cast<std::size_t>(x >> static_cast<shift_count>(i * L));
                if (block != std::size_t{0}) {
                        return N - (i * L) - static_cast<std::size_t>(std::bit_width(block));
                }
        }
        return N;
}

} // namespace xstd

#endif // XSTD_INTS_DETAIL_COUNTL_ZERO_HPP
