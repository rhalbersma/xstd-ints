//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_REVERSE_HPP
#define XSTD_INTS_BIT_RANGES_BIT_REVERSE_HPP

#include <xstd/ints/bit/detail/bit_reverse.hpp>               // bit_reverse
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range, mirror_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_range, block_t, blocks_of
#include <bit>                                                // IWYU pragma: keep; bit_reverse, where the standard library ships it
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // span

namespace xstd::ranges {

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

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_REVERSE_HPP
