//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_ROTR_HPP
#define XSTD_INTS_BIT_ROTR_HPP

#include <xstd/ints/bit/detail/block_output_range.hpp>  // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/detail/block_range.hpp>         // block_digits, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/rotl.hpp>                // rotl
#include <xstd/ints/bit/detail/shift_blocks.hpp>        // rotate_blocks_left
#include <xstd/ints/bit/detail/std_rotates.hpp>         // std_rotates_right
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // rotr
#include <cassert>                                      // assert
#include <cstddef>                                      // ptrdiff_t, size_t
#include <ranges>                                       // data, size
#include <span>                                         // span

// [bit.rotate]'s rotr over every unsigned integer xstd knows.
namespace xstd {

template<class T>
        requires ints::detail::std_rotates_right<T>
[[nodiscard]] constexpr auto rotr(T x, int s) noexcept
        -> T
{
        return std::rotr(x, s);
}

// Rotating right is rotating left the other way, the count reduced first so that negating it cannot overflow.
template<unsigned_integer T>
        requires (not ints::detail::std_rotates_right<T>)
[[nodiscard]] constexpr auto rotr(T x, int s) noexcept(nothrow_const_operators<T>)
        -> T
{
        return xstd::rotl(x, -(s % numeric_limits<T>::digits));
}

// The range read as one wide value turns towards its low end; a negative count turns it the other way.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto rotr(R const& blocks, std::ptrdiff_t s, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        if (not in.empty()) {
                // Reduced before anything is negated, so the most negative count cannot overflow.
                auto const bits    = in.size() * ints::detail::block_digits<R>;
                auto const modulus = static_cast<std::ptrdiff_t>(bits);
                auto const reduced = static_cast<std::size_t>(((s % modulus) + modulus) % modulus);
                ints::detail::rotate_blocks_left(in, to, (bits - reduced) % bits);
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_ROTR_HPP
