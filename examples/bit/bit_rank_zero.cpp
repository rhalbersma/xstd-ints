//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_zero.hpp>   // bit_rank_zero
#include <xstd/ints/bit/bit_select_zero.hpp> // bit_select_zero
#include <cstdint>                           // uint8_t
#include <print>                             // println
#include <ranges>                            // iota

auto main() -> int
{
        constexpr auto x = std::uint8_t{0b1010'0110};
        std::println("zeros of {:08b}", x);
        for (auto const i : std::views::iota(0, 9)) {
                std::println("below bit {}: {}", i, xstd::bit_rank_zero(x, i));
        }

        // Rank undoes select for the zeros as for the ones.
        static_assert(xstd::bit_rank_zero(x, xstd::bit_select_zero(x, 3)) == 3);
}
