//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_SHIFT_BLOCKS_HPP
#define XSTD_INTS_BIT_DETAIL_SHIFT_BLOCKS_HPP

#include <xstd/ints/bit/detail/block_range.hpp>         // block_at_bit
#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/shift_count.hpp>             // shift_count_t
#include <xstd/ints/detail/unsigned_abs.hpp>            // unsigned_abs
#include <algorithm>                                    // rotate
#include <cstddef>                                      // ptrdiff_t, size_t
#include <ranges>                                       // iota
#include <span>                                         // span

namespace xstd::ints::detail {

// A count's magnitude, capped at the range's bit count: shifting by that many or more leaves nothing either way.
template<integer S>
[[nodiscard]] constexpr auto capped_magnitude(S s, std::size_t bits) noexcept(nothrow_const_operators<S>)
        -> std::size_t
{
        auto const magnitude = xstd::unsigned_abs(s);
        using magnitude_type = decltype(magnitude);
        if constexpr (numeric_limits<magnitude_type>::digits > numeric_limits<std::size_t>::digits) {
                return magnitude >= static_cast<magnitude_type>(bits) ? bits : static_cast<std::size_t>(magnitude);
        } else {
                return static_cast<std::size_t>(magnitude) >= bits ? bits : static_cast<std::size_t>(magnitude);
        }
}

// Towards the low end by count bits, at most the range's: each block reads at or above its place, so low blocks go first.
template<class Block>
constexpr auto shift_blocks_right(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        for (auto const i : std::views::iota(0UZ, out.size())) {
                out[i] = block_at_bit(in, (i * digits) + count);
        }
}

// Towards the high end by count bits, at most the range's: each block reads at or below its place, so high blocks go first.
template<class Block>
constexpr auto shift_blocks_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const blocks     = count / digits;
        auto const bits       = count % digits;
        for (auto i = out.size() - 1UZ; i < out.size(); --i) {
                if (i < blocks) {
                        out[i] = Block{0};
                } else {
                        auto const high = static_cast<Block>(in[i - blocks] << static_cast<shift_count>(bits));
                        auto const low  = bits == 0UZ or i == blocks ? Block{0} : static_cast<Block>(in[i - blocks - 1UZ] >> static_cast<shift_count>(digits - bits));
                        out[i]          = static_cast<Block>(high | low);
                }
        }
}

// Towards the high end by count bits, below the range's, what leaves the top entering at the bottom.
template<class Block>
constexpr auto rotate_blocks_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const size       = in.size();
        auto const blocks     = count / digits;
        auto const bits       = count % digits;
        if (in.data() != out.data()) {
                for (auto const i : std::views::iota(0UZ, size)) {
                        auto const from = (i + size - blocks) % size;
                        auto const high = static_cast<Block>(in[from] << static_cast<shift_count>(bits));
                        auto const low  = bits == 0UZ ? Block{0} : static_cast<Block>(in[(from + size - 1UZ) % size] >> static_cast<shift_count>(digits - bits));
                        out[i]          = static_cast<Block>(high | low);
                }
        } else {
                // In place: the blocks turn first, then one pass from the top carries the leftover bits across each boundary.
                std::rotate(out.begin(), out.end() - static_cast<std::ptrdiff_t>(blocks), out.end());
                if (bits != 0UZ) {
                        auto const top = out[size - 1UZ];
                        for (auto i = size - 1UZ; 0UZ < i; --i) {
                                out[i] = static_cast<Block>(static_cast<Block>(out[i] << static_cast<shift_count>(bits)) | static_cast<Block>(out[i - 1UZ] >> static_cast<shift_count>(digits - bits)));
                        }
                        out[0UZ] = static_cast<Block>(static_cast<Block>(out[0UZ] << static_cast<shift_count>(bits)) | static_cast<Block>(top >> static_cast<shift_count>(digits - bits)));
                }
        }
}

// A signed count as the left turn it asks for, reduced below the range's bit count; right is left the other way.
[[nodiscard]] constexpr auto left_turn(std::ptrdiff_t s, std::size_t bits, bool right) noexcept
        -> std::size_t
{
        auto const modulus = static_cast<std::ptrdiff_t>(bits);
        auto const reduced = static_cast<std::size_t>(((s % modulus) + modulus) % modulus);
        return right ? (bits - reduced) % bits : reduced;
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_SHIFT_BLOCKS_HPP
