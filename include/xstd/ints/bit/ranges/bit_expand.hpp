//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_EXPAND_HPP
#define XSTD_INTS_BIT_RANGES_BIT_EXPAND_HPP

#include <xstd/ints/bit/detail/bit_expand.hpp>                // bit_expand
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_at_bit, block_range, block_t, blocks_of
#include <xstd/ints/bit/ranges/detail/popcount.hpp>           // ranges::popcount
#include <cassert>                                            // assert
#include <concepts>                                           // same_as
#include <ranges>                                             // data, iota, size
#include <span>                                               // span

namespace xstd::ranges {

// Each block draws its bits from where the lower blocks stopped, from the top down where the output is the source.
template<block_range R, block_range M, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
        requires std::same_as<ints::detail::block_t<R>, ints::detail::block_t<M>>
constexpr auto bit_expand(R const& src, M const& mask, Out&& out)
        -> void
{
        using block_type   = ints::detail::block_t<R>;
        auto const from    = ints::detail::blocks_of(src);
        auto const through = ints::detail::blocks_of(mask);
        auto const to      = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(from.size() == through.size() and from.size() == to.size());
        assert(ints::detail::aliases_exactly_or_not_at_all(from, to) and ints::detail::aliases_exactly_or_not_at_all(through, to));
        if (from.data() == to.data()) {
                // A block reads at or below its own place, so writing from the top overwrites no bit still to be read.
                auto consumed = 0UZ;
                for (auto const block : through) {
                        consumed += xstd::ranges::popcount(block);
                }
                for (auto i = to.size() - 1UZ; i < to.size(); --i) {
                        auto const mask_block = through[i];
                        consumed -= xstd::ranges::popcount(mask_block);
                        to[i] = xstd::bit_expand(ints::detail::block_at_bit(from, consumed), mask_block);
                }
        } else {
                auto consumed = 0UZ;
                for (auto const i : std::views::iota(0UZ, to.size())) {
                        auto const mask_block = through[i];
                        to[i]                 = xstd::bit_expand(ints::detail::block_at_bit(from, consumed), mask_block);
                        consumed += xstd::ranges::popcount(mask_block);
                }
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_EXPAND_HPP
