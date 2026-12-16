//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_reset_lowest_one.hpp>        // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/bit_reset_lowest_one.hpp> // ranges::bit_reset_lowest_one
#include <xstd/ints/bit/countr_zero.hpp>                 // countr_zero
#include <array>                                         // array
#include <cstdint>                                       // uint64_t, uint8_t
#include <print>                                         // println

auto main() -> int
{
        // Visiting each one of a word, lowest first: the position is its countr_zero, and clearing it moves on.
        for (auto x = std::uint8_t{0b1010'0110}; x != 0; x = xstd::bit_reset_lowest_one(x)) {
                std::println("{:08b}: a one at bit {}", x, xstd::countr_zero(x));
        }

        // In place over two blocks: the first block with a one gives it up, and the rest are left alone.
        auto blocks = std::array<std::uint64_t, 2>{0, 0b1100};
        xstd::ranges::bit_reset_lowest_one(blocks, blocks);
        std::println("blocks: {}, {}", blocks[0], blocks[1]);
}
