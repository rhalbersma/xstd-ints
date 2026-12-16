//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BYTESWAP_HPP
#define XSTD_INTS_BIT_RANGES_BYTESWAP_HPP

#include <xstd/ints/bit/detail/byteswap.hpp>                  // byteswap
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range, mirror_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_range, block_t, blocks_of
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // span

namespace xstd::ranges {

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

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BYTESWAP_HPP
