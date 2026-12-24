//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_SHL_HPP
#define XSTD_INTS_BIT_RANGES_SHL_HPP

#include <xstd/ints/bit/detail/shl.hpp>                       // shl
#include <xstd/ints/bit/ranges/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/ranges/detail/block_range.hpp>        // block_digits, block_range, block_t, blocks_of, max_few_blocks, static_block_count
#include <xstd/ints/bit/ranges/detail/shift.hpp>              // capped_magnitude, max_fixed_blocks, saturated_magnitude, shift_blocks_*, shift_few_*, shift_fixed_*, shift_left, shifts_left_by_one_in_a_loop, shifts_one_by_one
#include <xstd/ints/detail/integer.hpp>                       // integer
#include <bit>                                                // IWYU pragma: keep; shl, where the standard library ships it
#include <cassert>                                            // assert
#include <ranges>                                             // data, size
#include <span>                                               // dynamic_extent, span
#include <type_traits>                                        // remove_cvref_t

namespace xstd::ranges {

// The range read as one wide value moves towards its high end, zeros entering; a negative count moves it the other way.
template<block_range R, integer S, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto shl(R const& blocks, S s, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        constexpr auto fixed = ints::detail::static_block_count<std::remove_cvref_t<R>>;
        if constexpr (0UZ < fixed and fixed <= ints::detail::max_fixed_blocks) {
                auto const count = ints::detail::saturated_magnitude(s);
                if (s < S{0}) {
                        ints::detail::shift_fixed_right<fixed>(in, to, count);
                } else {
                        ints::detail::shift_fixed_left<fixed>(in, to, count);
                }
        } else if constexpr (fixed == std::dynamic_extent) {
                ints::detail::shift_left(in, to, s);
        } else if (fixed <= ints::detail::max_few_blocks or (ints::detail::shifts_left_by_one_in_a_loop and s == S{1} and fixed <= 12UZ) or ints::detail::shifts_one_by_one<block_type, fixed>(s)) {
                auto const count = ints::detail::capped_magnitude(s, in.size() * ints::detail::block_digits<R>);
                if (s < S{0}) {
                        ints::detail::shift_few_right(in, to, count);
                } else {
                        ints::detail::shift_few_left(in, to, count);
                }
        } else {
                auto const count = ints::detail::capped_magnitude(s, in.size() * ints::detail::block_digits<R>);
                if (s < S{0}) {
                        ints::detail::shift_blocks_right(in, to, count);
                } else {
                        ints::detail::shift_blocks_left(in, to, count);
                }
        }
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_SHL_HPP
