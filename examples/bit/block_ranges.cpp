//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_one.hpp>    // ranges::bit_rank_one
#include <xstd/ints/bit/bit_select_one.hpp>  // ranges::bit_select_one
#include <xstd/ints/bit/bit_select_zero.hpp> // ranges::bit_select_zero
#include <xstd/ints/bit/popcount.hpp>        // ranges::popcount
#include <xstd/ints/bit/shl.hpp>             // shl
#include <array>                             // array
#include <cstdint>                           // uint64_t
#include <iostream>                          // cout

auto main() -> int
{
        // 128 bits as two blocks, block 0 least significant: ones at positions 1, 63, 64 and 127.
        auto bits = std::array<std::uint64_t, 2>{0x8000'0000'0000'0002U, 0x8000'0000'0000'0001U};
        std::cout << "ones: " << xstd::ranges::popcount(bits) << '\n';

        auto const [position, missing] = xstd::ranges::bit_select_one(bits, 2UZ);
        std::cout << "one of rank 2 at bit " << position << ", missing " << missing << '\n';

        auto const past = xstd::ranges::bit_select_one(bits, 5UZ);
        std::cout << "one of rank 5 at bit " << past.position << ", missing " << past.missing << '\n';

        std::cout << "zero of rank 1 at bit " << xstd::ranges::bit_select_zero(bits, 1UZ).position << '\n';
        std::cout << "ones below bit 64: " << xstd::ranges::bit_rank_one(bits, 64UZ) << '\n';

        // In place: the output is the input, and the bit at 63 carries into the next block.
        xstd::shl(bits, 1, bits);
        std::cout << "after shl by 1, ones: " << xstd::ranges::popcount(bits) << ", the lowest at bit " << xstd::ranges::bit_select_one(bits, 0UZ).position << '\n';
}
