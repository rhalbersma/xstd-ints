//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_RESET_LOWEST_ONE_HPP
#define XSTD_INTS_BIT_RANGES_BIT_RESET_LOWEST_ONE_HPP

#include <xstd/ints/bit/detail/bit_reset_lowest_one.hpp>      // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_range, block_t, blocks_of
#include <xstd/ints/bit/ranges/detail/find_block.hpp>         // find_first_block_other_than
#include <algorithm>                                          // ranges::copy
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // span

namespace xstd::ranges {

// The lowest one of the range read as one wide value is cleared, in the first block that has a one.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_reset_lowest_one(R const& blocks, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        auto const i = ints::detail::find_first_block_other_than(in, block_type{0});
        if (in.data() != to.data()) {
                std::ranges::copy(in, to.begin());
        }
        // Only the lowest block holding a one changes: the wide x & (x - 1) borrows through the zero blocks below it.
        if (i < in.size()) {
                to[i] = xstd::bit_reset_lowest_one(in[i]);
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_RESET_LOWEST_ONE_HPP
