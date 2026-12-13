//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_one.hpp>   // bit_rank_one
#include <xstd/ints/bit/bit_select_one.hpp> // bit_select_one
#include <xstd/ints/bit/popcount.hpp>       // ranges::popcount
#include <xstd/ints/cstdint/int128.hpp>     // XSTD_HAS_INT128, uint128
#include <bitset>                           // bitset
#include <cstdint>                          // uint8_t
#include <iostream>                         // cout
#include <ranges>                           // iota

auto main() -> int
{
        constexpr auto x = std::uint8_t{0b1010'0110};
        std::cout << "ones of " << std::bitset<8>(x) << '\n';
        for (auto const i : std::views::iota(0UZ, 9UZ)) {
                std::cout << "below bit " << i << ": " << xstd::bit_rank_one(x, i) << '\n';
        }

        // The whole width counts every one, and rank undoes select.
        static_assert(xstd::bit_rank_one(x, 8UZ) == xstd::ranges::popcount(x));
        static_assert(xstd::bit_rank_one(x, xstd::ranges::bit_select_one(x, 2UZ)) == 2UZ);

#ifdef XSTD_HAS_INT128
        constexpr auto far_apart = static_cast<xstd::uint128>((xstd::uint128{1} << 100) | xstd::uint128{1});
        static_assert(xstd::bit_rank_one(far_apart, 100UZ) == 1UZ);
        static_assert(xstd::bit_rank_one(far_apart, 128UZ) == 2UZ);
#endif
}
