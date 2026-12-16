//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_FLOOR_HPP
#define XSTD_INTS_BIT_RANGES_BIT_FLOOR_HPP

#include <xstd/ints/bit/detail/bit_floor.hpp>                 // bit_floor
#include <xstd/ints/bit/detail/shift_count.hpp>               // shift_count_t
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_digits, block_range, block_t, blocks_of
#include <xstd/ints/bit/ranges/detail/countl_zero.hpp>        // ranges::countl_zero
#include <algorithm>                                          // fill
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // span

namespace xstd::ranges {

// The highest one of the range read as one wide value is kept and every bit below it cleared.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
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
        auto const width = (in.size() * digits) - xstd::ranges::countl_zero(blocks);
        std::ranges::fill(to, block_type{0});
        if (width != 0UZ) {
                to[(width - 1UZ) / digits] = static_cast<block_type>(block_type{1} << static_cast<shift_count>((width - 1UZ) % digits));
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_FLOOR_HPP
