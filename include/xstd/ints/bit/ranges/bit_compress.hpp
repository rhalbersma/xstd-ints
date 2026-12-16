//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_COMPRESS_HPP
#define XSTD_INTS_BIT_RANGES_BIT_COMPRESS_HPP

#include <xstd/ints/bit/detail/bit_compress.hpp>              // bit_compress
#include <xstd/ints/bit/detail/shift_count.hpp>               // shift_count_t
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_digits, block_range, block_t, blocks_of
#include <xstd/ints/bit/ranges/detail/popcount.hpp>           // ranges::popcount
#include <cassert>                                            // assert
#include <concepts>                                           // same_as
#include <ranges>                                             // data, iota, size
#include <span>                                               // span

namespace xstd::ranges {

// Each block's selection is packed above what the lower blocks selected, through one block that is written when full.
template<block_range R, block_range M, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
        requires std::same_as<ints::detail::block_t<R>, ints::detail::block_t<M>>
constexpr auto bit_compress(R const& src, M const& mask, Out&& out)
        -> void
{
        using block_type      = ints::detail::block_t<R>;
        using shift_count     = ints::detail::shift_count_t<block_type>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const from       = ints::detail::blocks_of(src);
        auto const through    = ints::detail::blocks_of(mask);
        auto const to         = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(from.size() == through.size() and from.size() == to.size());
        assert(ints::detail::aliases_exactly_or_not_at_all(from, to) and ints::detail::aliases_exactly_or_not_at_all(through, to));
        auto pending = block_type{0};
        auto filled  = 0UZ;
        auto written = 0UZ;
        for (auto const i : std::views::iota(0UZ, from.size())) {
                // Read before the write: the block written is never above this one, so the output may be an input.
                auto const packed = xstd::bit_compress(from[i], through[i]);
                auto const count  = xstd::ranges::popcount(through[i]);
                pending           = static_cast<block_type>(pending | static_cast<block_type>(packed << static_cast<shift_count>(filled)));
                if (filled + count >= digits) {
                        to[written] = pending;
                        ++written;
                        pending = filled == 0UZ ? block_type{0} : static_cast<block_type>(packed >> static_cast<shift_count>(digits - filled));
                        filled  = filled + count - digits;
                } else {
                        filled += count;
                }
        }
        for (; written < to.size(); ++written) {
                to[written] = pending;
                pending     = block_type{0};
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_COMPRESS_HPP
