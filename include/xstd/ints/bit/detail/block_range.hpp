//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP
#define XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cstddef>                                      // size_t
#include <ranges>                                       // contiguous_range, range_value_t, sized_range
#include <span>                                         // span

namespace xstd::ints::detail {

// Blocks in memory order, read as one wide unsigned integer: block 0 least significant, its low bit first.
template<class R>
concept block_range = std::ranges::contiguous_range<R> and std::ranges::sized_range<R> and unsigned_integer<std::ranges::range_value_t<R>>;

template<block_range R>
using block_t = std::ranges::range_value_t<R>;

template<block_range R>
inline constexpr auto block_digits = static_cast<std::size_t>(numeric_limits<block_t<R>>::digits);

template<block_range R>
inline constexpr auto nothrow_blocks = nothrow_const_operators<block_t<R>>;

// The blocks as a span, whatever the range: a C array, a std::array, a std::vector or a span already.
template<block_range R>
[[nodiscard]] constexpr auto blocks_of(R const& blocks) noexcept
        -> std::span<block_t<R> const>
{
        return std::span<block_t<R> const>(std::ranges::data(blocks), std::ranges::size(blocks));
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP
