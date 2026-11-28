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
#include <algorithm>                                    // min
#include <cstddef>                                      // size_t
#include <numeric>                                      // gcd
#include <ranges>                                       // iota
#include <span>                                         // span
#include <utility>                                      // swap

namespace xstd::ints::detail {

// A count's magnitude, capped at the range's bit count: shifting by that many or more leaves nothing either way.
template<integer S>
[[nodiscard]] constexpr auto capped_magnitude(S s, std::size_t bits) noexcept(nothrow_const_operators<S>)
        -> std::size_t
{
        auto const magnitude = xstd::unsigned_abs(s);
        using magnitude_type = decltype(magnitude);
        if constexpr (numeric_limits<magnitude_type>::digits > numeric_limits<std::size_t>::digits) {
                return static_cast<std::size_t>(std::min(magnitude, static_cast<magnitude_type>(bits)));
        } else {
                return std::min(static_cast<std::size_t>(magnitude), bits);
        }
}

// Towards the low end by count bits, at most the range's: a block reads at or above its place, so low ones go first.
template<class Block>
constexpr auto shift_blocks_right(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        for (auto const i : std::views::iota(0UZ, out.size())) {
                out[i] = block_at_bit(in, (i * digits) + count);
        }
}

// Towards the high end by count bits, at most the range's: a block reads at or below its place, so high ones go first.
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
                // In place the blocks turn by cycles, each index reduced by the size: GCC 15 misreads std::rotate's.
                for (auto const start : std::views::iota(0UZ, std::gcd(size, blocks))) {
                        auto held = out[start];
                        auto at   = start;
                        do {
                                at = (at + blocks) % size;
                                std::swap(held, out[at]);
                        } while (at != start);
                }
                // Then one pass from the top carries the leftover bits across each boundary.
                if (bits != 0UZ) {
                        auto const top = out[size - 1UZ];
                        for (auto i = size - 1UZ; 0UZ < i; --i) {
                                out[i] = static_cast<Block>(static_cast<Block>(out[i] << static_cast<shift_count>(bits)) | static_cast<Block>(out[i - 1UZ] >> static_cast<shift_count>(digits - bits)));
                        }
                        out[0UZ] = static_cast<Block>(static_cast<Block>(out[0UZ] << static_cast<shift_count>(bits)) | static_cast<Block>(top >> static_cast<shift_count>(digits - bits)));
                }
        }
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_SHIFT_BLOCKS_HPP
