//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/ints/bit/bit_rank_zero.hpp> // bit_rank_zero
#include <cstdint>                         // uint32_t

// The width is a position a rank may ask about, as the end of a range is; one past it names no bit at all.
auto main() -> int
{
        auto const volatile position = 33UZ;
        static_cast<void>(xstd::bit_rank_zero(std::uint32_t{0b1011U}, position));
}
