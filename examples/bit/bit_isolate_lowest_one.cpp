//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_isolate_lowest_one.hpp> // bit_isolate_lowest_one
#include <array>                                    // array
#include <bitset>                                   // bitset
#include <cstdint>                                  // uint64_t, uint8_t
#include <iostream>                                 // cout

auto main() -> int
{
        constexpr auto x = std::uint8_t{0b1010'0110};
        std::cout << std::bitset<8>(x) << " -> " << std::bitset<8>(xstd::bit_isolate_lowest_one(x)) << '\n';

        // Zero has no lowest one, and stays zero.
        static_assert(xstd::bit_isolate_lowest_one(std::uint8_t{0}) == 0);

        // In place over two blocks: only the lowest one of the wide value survives.
        auto blocks = std::array<std::uint64_t, 2>{0, 0b1100};
        xstd::bit_isolate_lowest_one(blocks, blocks);
        std::cout << "blocks: " << blocks[0] << ", " << blocks[1] << '\n';
}
