//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_SHR_HPP
#define XSTD_INTS_BIT_SHR_HPP

#include <xstd/ints/bit/detail/shift.hpp>               // shift, shift_direction
#include <xstd/ints/bit/detail/std_shifts.hpp>          // XSTD_HAS_STD_SHIFTS, std_shifts
#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <bit>                                          // IWYU pragma: keep; shr, where the standard library ships it
#include <xstd/ints/bit/detail/block_range.hpp>         // aliases_exactly_or_not_at_all, block_digits, block_output_range, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/shift_blocks.hpp>        // capped_magnitude, left_turn, rotate_blocks_left, shift_blocks_left, shift_blocks_right
#include <cassert>                                      // assert
#include <cstddef>                                      // ptrdiff_t, size_t
#include <ranges>                                       // data, size
#include <span>                                         // span

// P3793R2's shr over every pair of integers xstd knows: any count is in range, a negative one shifting the other way.
namespace xstd {

#ifdef XSTD_HAS_STD_SHIFTS

template<class T, class S>
        requires ints::detail::std_shifts<T, S>
[[nodiscard]] constexpr auto shr(T x, S s) noexcept
        -> T
{
        return std::shr(x, s);
}

#endif

template<integer T, integer S>
        requires (not ints::detail::std_shifts<T, S>)
[[nodiscard]] constexpr auto shr(T x, S s) noexcept(nothrow_const_operators<T> and nothrow_const_operators<S>)
        -> T
{
        return ints::detail::shift(x, s, ints::detail::shift_direction::right);
}

// The range read as one wide value moves towards its low end, zeros entering; a negative count moves it the other way.
template<ints::detail::block_range R, integer S, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto shr(R const& blocks, S s, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        auto const count = ints::detail::capped_magnitude(s, in.size() * ints::detail::block_digits<R>);
        if (s < S{0}) {
                ints::detail::shift_blocks_left(in, to, count);
        } else {
                ints::detail::shift_blocks_right(in, to, count);
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_SHR_HPP
