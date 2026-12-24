//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_OUTPUT_RANGE_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_OUTPUT_RANGE_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <algorithm>                                    // reverse_copy, transform
#include <array>                                        // array
#include <concepts>                                     // same_as
#include <functional>                                   // greater_equal
#include <ranges>                                       // borrowed_range, contiguous_range, iota, range_reference_t, sized_range
#include <span>                                         // span
#include <type_traits>                                  // is_lvalue_reference_v

namespace xstd::ints::detail {

// Where a result is written: blocks of the input's type in contiguous storage that outlives the call.
template<class Out, class Block>
concept block_output_range =
        std::ranges::contiguous_range<Out> and std::ranges::sized_range<Out> and
        std::same_as<std::ranges::range_reference_t<Out>, Block&> and
        (std::is_lvalue_reference_v<Out> or std::ranges::borrowed_range<Out>);

// An output may be the input itself, block for block, or lie wholly apart from it: an overlap in between is refused.
template<class Block>
[[nodiscard]] constexpr auto aliases_exactly_or_not_at_all(std::span<Block const> in, std::span<Block> out) noexcept
        -> bool
{
        if consteval {
                return true;
        } else {
                // Bitwise, not short-circuited: every operand is cheap, and an assert's condition should add no branch.
                auto const at_or_after = std::greater_equal<Block const*>();
                auto const same        = static_cast<unsigned>(in.data() == out.data()) & static_cast<unsigned>(in.size() == out.size());
                auto const apart       = static_cast<unsigned>(at_or_after(in.data(), out.data() + out.size())) | static_cast<unsigned>(at_or_after(out.data(), in.data() + in.size()));
                return (same | apart) != 0U;
        }
}

// Each block mirrored and sent to the mirror of its place, which reverses whatever unit mirror reverses within a block.
template<class Block, class Mirror>
constexpr auto mirror_range(std::span<Block const> in, std::span<Block> out, Mirror mirror) noexcept(nothrow_const_operators<Block>)
        -> void
{
        auto const size = in.size();
        if (in.data() == out.data()) {
                // Four blocks from each end trade places through buffers, so the reversing and the mirroring both vectorize.
                constexpr auto lanes = 4;
                auto const grouped   = size / (2UZ * lanes);
                auto low             = out.begin();
                auto high            = out.end();
                for ([[maybe_unused]] auto const group : std::views::iota(0UZ, grouped)) {
                        std::array<Block, lanes> lows;  // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                        std::array<Block, lanes> highs; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                        std::reverse_copy(low, low + lanes, lows.begin());
                        std::reverse_copy(high - lanes, high, highs.begin());
                        low = std::transform(highs.begin(), highs.end(), low, mirror);
                        high -= lanes;
                        std::transform(lows.begin(), lows.end(), high, mirror);
                }
                for (auto const i : std::views::iota(grouped * lanes, size / 2UZ)) {
                        auto const front    = mirror(out[i]);
                        out[i]              = mirror(out[size - 1UZ - i]);
                        out[size - 1UZ - i] = front;
                }
                if (size % 2UZ != 0UZ) {
                        out[size / 2UZ] = mirror(out[size / 2UZ]);
                }
        } else {
                for (auto const i : std::views::iota(0UZ, size)) {
                        out[i] = mirror(in[size - 1UZ - i]);
                }
        }
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_OUTPUT_RANGE_HPP
