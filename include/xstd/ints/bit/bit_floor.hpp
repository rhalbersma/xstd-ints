//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_FLOOR_HPP
#define XSTD_INTS_BIT_BIT_FLOOR_HPP

#include <xstd/ints/detail/bit_width.hpp>               // bit_width
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/shift_count.hpp>             // shift_count_t
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // bit_floor
#include <xstd/ints/bit/detail/block_range.hpp>         // aliases_exactly_or_not_at_all, block_digits, block_output_range, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/countl_zero_blocks.hpp>  // countl_zero
#include <algorithm>                                    // fill
#include <cstddef>                                      // size_t
#include <ranges>                                       // data, size
#include <span>                                         // span
#include <cassert>                                      // assert

// [bit.pow.two]'s bit_floor over every unsigned integer xstd knows.
namespace xstd {

// Constrained on the call, so constraint and body cannot drift: std::unsigned_integral admits what <bit> refuses.
template<class T>
        requires requires (T x) { std::bit_floor(x); }
[[nodiscard]] constexpr auto bit_floor(T x) noexcept
        -> T
{
        return std::bit_floor(x);
}

// The highest one on its own, and zero for zero.
template<unsigned_integer T>
        requires (not requires (T x) { std::bit_floor(x); })
[[nodiscard]] constexpr auto bit_floor(T x) noexcept(nothrow_const_operators<T>)
        -> T
{
        if (x == T{0}) {
                return T{0};
        }
        return static_cast<T>(T{1} << static_cast<ints::detail::shift_count_t<T>>(xstd::bit_width(x) - 1));
}

// The highest one of the range read as one wide value is kept and every bit below it cleared.
template<ints::detail::block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_floor(R const& blocks, Out&& out)
        -> void
{
        using block_type      = ints::detail::block_t<R>;
        using shift_count     = ints::detail::shift_count_t<block_type>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const in         = ints::detail::blocks_of(blocks);
        auto const to         = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        // Read before the output is cleared, which may be the input.
        auto const width = (in.size() * digits) - xstd::countl_zero(blocks);
        std::ranges::fill(to, block_type{0});
        if (width != 0UZ) {
                to[(width - 1UZ) / digits] = static_cast<block_type>(block_type{1} << static_cast<shift_count>((width - 1UZ) % digits));
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_FLOOR_HPP
