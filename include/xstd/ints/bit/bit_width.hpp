//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_WIDTH_HPP
#define XSTD_INTS_BIT_BIT_WIDTH_HPP

#include <xstd/ints/bit/detail/block_range.hpp>         // block_digits, block_range, nothrow_blocks
#include <xstd/ints/bit/detail/countl_zero_blocks.hpp>  // ranges::countl_zero
#include <xstd/ints/detail/bit_width.hpp>               // IWYU pragma: export; bit_width
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cstddef>                                      // size_t
#include <ranges>                                       // size

namespace xstd::ranges {

// A word read as a range of one block.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_width(T x) noexcept(nothrow_const_operators<T>)
        -> std::size_t
{
        return static_cast<std::size_t>(xstd::bit_width(x));
}

// The bits below and including the highest one of the range.
template<block_range R>
[[nodiscard]] constexpr auto bit_width(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> std::size_t
{
        return (std::ranges::size(blocks) * ints::detail::block_digits<R>)-xstd::ranges::countl_zero(blocks);
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_BIT_WIDTH_HPP
