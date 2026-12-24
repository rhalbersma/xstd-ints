//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_ISOLATE_LOWEST_ONE_HPP
#define XSTD_INTS_BIT_RANGES_BIT_ISOLATE_LOWEST_ONE_HPP

#include <xstd/ints/bit/detail/bit_isolate_lowest_one.hpp>    // bit_isolate_lowest_one
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_range, block_t, blocks_of
#include <xstd/ints/bit/ranges/detail/find_block.hpp>         // find_first_block_other_than
#include <algorithm>                                          // ranges::fill
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // span

namespace xstd::ranges {

// Every block is cleared except the first that has a one, which keeps only its lowest one.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_isolate_lowest_one(R const& blocks, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        auto const i = ints::detail::find_first_block_other_than(in, block_type{0});
        // Read before the fill, as the output may be the input: the wide x & -x keeps only that block's lowest one.
        auto const lowest = i < in.size() ? xstd::bit_isolate_lowest_one(in[i]) : block_type{0};
        std::ranges::fill(to, block_type{0});
        if (i < in.size()) {
                to[i] = lowest;
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_ISOLATE_LOWEST_ONE_HPP
