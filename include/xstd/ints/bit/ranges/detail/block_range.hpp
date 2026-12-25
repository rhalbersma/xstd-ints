//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_RANGE_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_RANGE_HPP

#include <xstd/ints/bit/detail/shift_count.hpp>         // shift_count_t
#include <xstd/ints/detail/block_range.hpp>             // IWYU pragma: export; block_range
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <array>                                        // array
#include <cstddef>                                      // size_t
#include <ranges>                                       // data, range_value_t, size
#include <span>                                         // dynamic_extent, span

namespace xstd::ints::detail {

// Unconstrained, so that GCC sees through it: its checking builds misfile a constrained alias's specializations.
template<class R>
using block_t = std::ranges::range_value_t<R>;

template<block_range R>
inline constexpr auto block_digits = static_cast<std::size_t>(numeric_limits<block_t<R>>::digits);

template<block_range R>
inline constexpr auto nothrow_blocks = nothrow_const_operators<block_t<R>>;

// Up to this many blocks are taken one by one: a vector loop or a memmove costs more to set up than it saves on them.
inline constexpr auto max_few_blocks = 8UZ;

// The blocks a range holds where its type fixes how many: a C array, a std::array or a span of static extent.
template<class R>
inline constexpr auto static_block_count = std::dynamic_extent;

template<class Block, std::size_t K>
inline constexpr auto static_block_count<Block[K]> = K; // NOLINT(modernize-avoid-c-arrays)

template<class Block, std::size_t K>
inline constexpr auto static_block_count<std::array<Block, K>> = K;

template<class Block, std::size_t K>
inline constexpr auto static_block_count<std::span<Block, K>> = K;

// The blocks as a span, whatever the range: a C array, a std::array, a std::vector or a span already.
template<block_range R>
[[nodiscard]] constexpr auto blocks_of(R const& blocks) noexcept
        -> std::span<block_t<R> const>
{
        return std::span<block_t<R> const>(std::ranges::data(blocks), std::ranges::size(blocks));
}

// The block's worth of bits that starts at bit position at, with zeros where the range has ended.
template<class Block>
[[nodiscard]] constexpr auto block_at_bit(std::span<Block const> blocks, std::size_t at) noexcept(nothrow_const_operators<Block>)
        -> Block
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const index      = at / digits;
        auto const shift      = at % digits;
        if (index >= blocks.size()) {
                return Block{0};
        }
        auto const low = static_cast<Block>(blocks[index] >> static_cast<shift_count>(shift));
        if (shift == 0UZ or index + 1UZ >= blocks.size()) {
                return static_cast<Block>(low); // cast, as -Wnrvo reports a named local of class type that is copied out
        }
        return static_cast<Block>(low | static_cast<Block>(blocks[index + 1UZ] << static_cast<shift_count>(digits - shift)));
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_RANGES_DETAIL_BLOCK_RANGE_HPP
