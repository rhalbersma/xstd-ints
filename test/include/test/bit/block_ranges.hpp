//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TEST_BIT_BLOCK_RANGES_HPP
#define TEST_BIT_BLOCK_RANGES_HPP

#include <xstd/ints/cstdint.hpp> // XSTD_HAS_INT128, uint128
#include <test/bit/sweep.hpp>    // TEST_HAS_BIT_PRECISE_BIT, width
#include <array>                 // array
#include <cstddef>               // size_t
#include <cstdint>               // uint16_t, uint32_t, uint64_t, uint8_t
#include <ranges>                // iota
#include <tuple>                 // tuple, tuple_cat
#include <utility>               // declval

// A wide value and the blocks it splits into, so that a range overload is checked against the word form it extends.
namespace test {

template<class Wide, class Block>
struct split
{
        using wide_type  = Wide;
        using block_type = Block;
};

// The blocks of a wide value, least significant first.
template<class Block, class Wide>
[[nodiscard]] constexpr auto blocks_of(Wide value) noexcept
        -> std::array<Block, width<Wide> / width<Block>>
{
        auto blocks = std::array<Block, width<Wide> / width<Block>>{};
        for (auto const i : std::views::iota(0UZ, blocks.size())) {
                // Named, not written in the shift: on x86 MSVC the cast is a no-op, and C4554 flags the bare product.
                auto const offset = static_cast<unsigned>(i * width<Block>);
                blocks[i]         = static_cast<Block>(value >> offset);
        }
        return blocks;
}

// The wide value a range of blocks makes up, block 0 least significant.
template<class Wide, class Block, std::size_t K>
[[nodiscard]] constexpr auto joined(std::array<Block, K> const& blocks) noexcept
        -> Wide
{
        auto value = Wide{0};
        for (auto const i : std::views::iota(0UZ, K)) {
                auto const offset = static_cast<unsigned>(i * width<Block>);
                value             = static_cast<Wide>(value | static_cast<Wide>(static_cast<Wide>(blocks[i]) << offset));
        }
        return value;
}

using narrow_splits = std::tuple<
        split<std::uint16_t, std::uint8_t>, split<std::uint32_t, std::uint8_t>, split<std::uint64_t, std::uint8_t>,
        split<std::uint64_t, std::uint16_t>, split<std::uint64_t, std::uint32_t>>;

#ifdef XSTD_HAS_INT128
using int128_splits = std::tuple<split<xstd::uint128, std::uint64_t>, split<xstd::uint128, std::uint32_t>>;
#else
using int128_splits = std::tuple<>;
#endif

#if defined(TEST_HAS_BIT_PRECISE_BIT) && __BITINT_MAXWIDTH__ >= 256
using bit_precise_splits = std::tuple<split<xstd::bit_uint<192>, std::uint64_t>, split<xstd::bit_uint<256>, std::uint64_t>>;
#else
using bit_precise_splits = std::tuple<>;
#endif

using block_splits = decltype(std::tuple_cat(std::declval<narrow_splits>(), std::declval<int128_splits>(), std::declval<bit_precise_splits>()));

} // namespace test

#endif // TEST_BIT_BLOCK_RANGES_HPP
