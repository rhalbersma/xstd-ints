//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP
#define XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/shift_count.hpp>             // shift_count_t
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <concepts>                                     // same_as
#include <cstddef>                                      // size_t
#include <functional>                                   // greater_equal
#include <ranges>                                       // borrowed_range, contiguous_range, iota, range_reference_t, range_value_t, sized_range
#include <span>                                         // span
#include <type_traits>                                  // is_lvalue_reference_v

namespace xstd::ints::detail {

// Blocks in memory order, read as one wide unsigned integer: block 0 least significant, its low bit first.
template<class R>
concept block_range = std::ranges::contiguous_range<R> and std::ranges::sized_range<R> and unsigned_integer<std::ranges::range_value_t<R>>;

// Unconstrained, so that GCC sees through it: its checking builds misfile a constrained alias's specializations.
template<class R>
using block_t = std::ranges::range_value_t<R>;

template<block_range R>
inline constexpr auto block_digits = static_cast<std::size_t>(numeric_limits<block_t<R>>::digits);

template<block_range R>
inline constexpr auto nothrow_blocks = nothrow_const_operators<block_t<R>>;

// The blocks as a span, whatever the range: a C array, a std::array, a std::vector or a span already.
template<block_range R>
[[nodiscard]] constexpr auto blocks_of(R const& blocks) noexcept
        -> std::span<block_t<R> const>
{
        return std::span<block_t<R> const>(std::ranges::data(blocks), std::ranges::size(blocks));
}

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
                return low;
        }
        return static_cast<Block>(low | static_cast<Block>(blocks[index + 1UZ] << static_cast<shift_count>(digits - shift)));
}

// Each block mirrored and sent to the mirror of its place, which reverses whatever unit mirror reverses within a block.
template<class Block, class Mirror>
constexpr auto mirror_range(std::span<Block const> in, std::span<Block> out, Mirror mirror) noexcept(nothrow_const_operators<Block>)
        -> void
{
        auto const size = in.size();
        if (in.data() == out.data()) {
                for (auto const i : std::views::iota(0UZ, size / 2UZ)) {
                        auto const low      = mirror(out[i]);
                        out[i]              = mirror(out[size - 1UZ - i]);
                        out[size - 1UZ - i] = low;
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

#endif // XSTD_INTS_BIT_DETAIL_BLOCK_RANGE_HPP
