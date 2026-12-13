//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_zero.hpp>   // bit_rank_zero
#include <xstd/ints/bit/bit_select_zero.hpp> // bit_select_zero
#include <bitset>                            // bitset
#include <cstdint>                           // uint8_t
#include <iostream>                          // cout
#include <ranges>                            // iota

auto main() -> int
{
        constexpr auto x = std::uint8_t{0b1010'0110};
        std::cout << "zeros of " << std::bitset<8>(x) << '\n';
        for (auto const i : std::views::iota(0UZ, 9UZ)) {
                std::cout << "below bit " << i << ": " << xstd::bit_rank_zero(x, i) << '\n';
        }

        // Rank undoes select for the zeros as for the ones.
        static_assert(xstd::bit_rank_zero(x, xstd::ranges::bit_select_zero(x, 3UZ)) == 3UZ);
}
