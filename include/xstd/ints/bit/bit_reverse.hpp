//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_REVERSE_HPP
#define XSTD_INTS_BIT_BIT_REVERSE_HPP

#include <xstd/ints/bit/detail/block_output_range.hpp>  // aliases_exactly_or_not_at_all, block_output_range, mirror_range
#include <xstd/ints/bit/detail/block_range.hpp>         // block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/block_reverse.hpp>       // block_reverse
#include <xstd/ints/bit/detail/mirror_blocks.hpp>       // mirror_blocks
#include <xstd/ints/bit/detail/std_permutes_bits.hpp>   // XSTD_HAS_STD_BIT_PERMUTATIONS, std_permutes_bits
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // IWYU pragma: keep; bit_reverse, where the standard library ships it
#include <cassert>                                      // assert
#include <cstddef>                                      // size_t
#include <ranges>                                       // data, size
#include <span>                                         // span

// P3104R5's bit_reverse, over every unsigned integer xstd knows.
namespace xstd {

#ifdef XSTD_HAS_STD_BIT_PERMUTATIONS

template<class T>
        requires ints::detail::std_permutes_bits<T>
[[nodiscard]] constexpr auto bit_reverse(T x) noexcept
        -> T
{
        return std::bit_reverse(x);
}

#endif

// Mirroring each block's bits, so bit k of x becomes bit N - 1 - k.
template<unsigned_integer T>
        requires (not ints::detail::std_permutes_bits<T>)
[[nodiscard]] constexpr auto bit_reverse(T x) noexcept(nothrow_const_operators<T>)
        -> T
{
        // A lambda rather than the function: GCC inlines neither block through a function passed as an argument.
        return ints::detail::mirror_blocks(x, [](std::size_t block) noexcept -> std::size_t { return ints::detail::block_reverse(block); });
}

// The range read as one wide value has its bits reversed: each block's, and the blocks' own order.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_reverse(R const& blocks, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        ints::detail::mirror_range(in, to, [](block_type block) -> block_type { return xstd::bit_reverse(block); });
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_REVERSE_HPP
