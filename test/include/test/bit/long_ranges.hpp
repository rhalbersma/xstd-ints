//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TEST_BIT_LONG_RANGES_HPP
#define TEST_BIT_LONG_RANGES_HPP

#include <xstd/ints/cstdint.hpp> // XSTD_HAS_INT128, uint128
#include <test/bit/sweep.hpp>    // width
#include <algorithm>             // min
#include <array>                 // array
#include <cstddef>               // ptrdiff_t, size_t
#include <cstdint>               // uint32_t, uint64_t, uint8_t
#include <ranges>                // iota
#include <span>                  // span
#include <tuple>                 // tuple
#include <utility>               // index_sequence

// Ranges wider than any integer, checked against an oracle that moves them bit by bit.
namespace test {

#ifdef XSTD_HAS_INT128
using long_range_blocks = std::tuple<std::uint8_t, std::uint32_t, std::uint64_t, xstd::uint128>;
#else
using long_range_blocks = std::tuple<std::uint8_t, std::uint32_t, std::uint64_t>;
#endif

// Either side of each length where the implementation changes form, and a few lengths beyond the last.
using long_range_lengths = std::index_sequence<1, 2, 3, 8, 9, 10, 11, 12, 13, 16, 17, 24, 33, 64, 65, 150>;

// What enters where the bits have moved away.
enum class vacated : std::uint8_t
{
        zeros,
        wrapped,
};

// Blocks whose bits follow no pattern that a misplaced block could repeat.
template<class Block, std::size_t K>
[[nodiscard]] constexpr auto scrambled_blocks() noexcept
        -> std::array<Block, K>
{
        auto blocks = std::array<Block, K>{};
        auto state  = std::uint64_t{0x9E37'79B9'7F4A'7C15};
        for (auto& block : blocks) {
                for (auto const i : std::views::iota(0UZ, width<Block>)) {
                        state ^= state << 13U;
                        state ^= state >> 7U;
                        state ^= state << 17U;
                        block = static_cast<Block>(block | static_cast<Block>(static_cast<Block>(state & 1U) << static_cast<unsigned>(i)));
                }
        }
        return blocks;
}

// The bits moved one at a time towards the high end, or towards the low end for a negative count.
template<vacated Vacated, class Block, std::size_t K>
[[nodiscard]] constexpr auto moved_bit_by_bit(std::array<Block, K> const& blocks, std::ptrdiff_t s) noexcept
        -> std::array<Block, K>
{
        constexpr auto L = static_cast<std::ptrdiff_t>(width<Block>);
        constexpr auto N = static_cast<std::ptrdiff_t>(K) * L;
        auto result      = std::array<Block, K>{};
        for (auto const to : std::views::iota(std::ptrdiff_t{0}, N)) {
                auto from = to - s;
                if constexpr (Vacated == vacated::wrapped) {
                        from = ((from % N) + N) % N;
                }
                if (0 <= from and from < N) {
                        auto const bit = static_cast<Block>(static_cast<Block>(blocks[static_cast<std::size_t>(from / L)] >> static_cast<unsigned>(from % L)) & Block{1});
                        auto& block    = result[static_cast<std::size_t>(to / L)];
                        block          = static_cast<Block>(block | static_cast<Block>(bit << static_cast<unsigned>(to % L)));
                }
        }
        return result;
}

// How many of a range's moves by s disagree with what is expected: apart and in place, as an array and through a span.
template<class Block, std::size_t K, class F>
[[nodiscard]] constexpr auto long_range_mismatches_at(std::array<Block, K> const& blocks, std::ptrdiff_t s, std::array<Block, K> const& expected, F move)
        -> std::size_t
{
        auto apart = std::array<Block, K>{};
        move(blocks, s, apart);
        auto in_place = blocks;
        move(in_place, s, in_place);
        auto spanned_apart = std::array<Block, K>{};
        move(std::span<Block const>(blocks), s, std::span<Block>(spanned_apart));
        auto spanned    = blocks;
        auto const view = std::span<Block>(spanned);
        move(view, s, view);
        return (apart == expected ? 0UZ : 1UZ) + (in_place == expected ? 0UZ : 1UZ) + (spanned_apart == expected ? 0UZ : 1UZ) + (spanned == expected ? 0UZ : 1UZ);
}

// Counts of whole blocks up to the range's width, all of them unless it is long, with none, one and all but one bit.
template<vacated Vacated, int Sign, class Block, std::size_t K, class F>
[[nodiscard]] constexpr auto long_range_mismatches(F move)
        -> std::size_t
{
        constexpr auto L      = static_cast<std::ptrdiff_t>(width<Block>);
        constexpr auto few    = 24UZ;
        constexpr auto stride = K <= few ? 1UZ : (K / few) + 1UZ;
        auto const blocks     = scrambled_blocks<Block, K>();
        auto result           = 0UZ;
        for (auto whole = 0UZ; whole < K + stride; whole += stride) {
                for (auto const bits : std::array<std::ptrdiff_t, 3>{0, 1, L - 1}) {
                        auto const s = (static_cast<std::ptrdiff_t>(std::min(whole, K)) * L) + bits;
                        result += long_range_mismatches_at(blocks, s, moved_bit_by_bit<Vacated>(blocks, Sign * s), move);
                        result += long_range_mismatches_at(blocks, -s, moved_bit_by_bit<Vacated>(blocks, -Sign * s), move);
                }
        }
        return result;
}

// The same over each length in turn.
template<vacated Vacated, int Sign, class Block, class F, std::size_t... K>
[[nodiscard]] constexpr auto long_ranges_mismatches(F move, std::index_sequence<K...> /* lengths */)
        -> std::size_t
{
        return (0UZ + ... + long_range_mismatches<Vacated, Sign, Block, K>(move));
}

} // namespace test

#endif // TEST_BIT_LONG_RANGES_HPP
