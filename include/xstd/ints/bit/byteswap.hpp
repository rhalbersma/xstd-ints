//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BYTESWAP_HPP
#define XSTD_INTS_BIT_BYTESWAP_HPP

#include <xstd/ints/bit/detail/block_output_range.hpp>  // aliases_exactly_or_not_at_all, block_output_range, mirror_range
#include <xstd/ints/bit/detail/block_range.hpp>         // block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/mirror_blocks.hpp>       // mirror_blocks
#include <xstd/ints/bit/detail/std_swaps_bytes.hpp>     // std_swaps_bytes
#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/make_unsigned.hpp>           // make_unsigned_t
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <bit>                                          // byteswap
#include <cassert>                                      // assert
#include <cstddef>                                      // size_t
#include <ranges>                                       // data, size
#include <span>                                         // span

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

// The range read as one wide value has its bytes reversed: each block's, and the blocks' own order.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto byteswap(R const& blocks, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        ints::detail::mirror_range(in, to, [](block_type block) -> block_type { return xstd::byteswap(block); });
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BYTESWAP_HPP
