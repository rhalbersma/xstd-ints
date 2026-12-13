//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/popcount.hpp>         // ranges::popcount
#include <xstd/ints/concepts/block_range.hpp> // block_range
#include <array>                              // array
#include <cstddef>                            // byte, size_t
#include <cstdint>                            // int64_t, uint8_t, uint32_t, uint64_t
#include <iostream>                           // cout
#include <ranges>                             // empty
#include <span>                               // span
#include <vector>                             // vector

static_assert(xstd::block_range<std::array<std::uint64_t, 4>>);
static_assert(xstd::block_range<std::vector<std::uint8_t>>);
static_assert(xstd::block_range<std::span<std::uint32_t const>>);

// vector<bool> packs its own bits, signed words and bytes are no unsigned integers, and volatile asks for every read.
static_assert(not xstd::block_range<std::vector<bool>>);
static_assert(not xstd::block_range<std::array<std::int64_t, 4>>);
static_assert(not xstd::block_range<std::vector<std::byte>>);
static_assert(not xstd::block_range<std::span<std::uint32_t volatile>>);

// The share of bits set, for any container of words: the population over the width.
template<xstd::block_range R>
[[nodiscard]] auto density(R const& blocks)
        -> double
{
        if (std::ranges::empty(blocks)) {
                return 0.0;
        }
        return static_cast<double>(xstd::ranges::popcount(blocks)) / static_cast<double>(std::span(blocks).size_bytes() * 8UZ);
}

auto main() -> int
{
        std::cout << density(std::array<std::uint64_t, 2>{~std::uint64_t{0}, 0}) << '\n';
        std::cout << density(std::vector<std::uint8_t>{0x0F, 0x01, 0x00, 0x80}) << '\n';
        std::cout << density(std::vector<std::uint32_t>{}) << '\n';
}
