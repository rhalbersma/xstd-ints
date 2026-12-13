//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_RANK_ONE_HPP
#define XSTD_INTS_BIT_BIT_RANK_ONE_HPP

#include <xstd/ints/bit/detail/block_range.hpp>     // block_digits, block_range, blocks_of
#include <xstd/ints/bit/detail/low_bits.hpp>        // low_bits
#include <xstd/ints/bit/detail/popcount_blocks.hpp> // ranges::popcount
#include <xstd/ints/detail/numeric_limits.hpp>      // numeric_limits
#include <xstd/ints/detail/popcount.hpp>            // popcount
#include <xstd/ints/detail/unsigned_integer.hpp>    // unsigned_integer
#include <cassert>                                  // assert
#include <cstddef>                                  // size_t
#include <utility>                                  // unreachable

namespace xstd {

// The ones of x below position i: every one where i is the width, which a mask by a shift of the width cannot give.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_rank_one(T x, int i)
        -> int
{
        assert(0 <= i and i <= numeric_limits<T>::digits);
        // As P3104R6 has it for bit_repeat: a call violating the precondition is no constant expression, NDEBUG or not.
        if consteval {
                if (i < 0 or i > numeric_limits<T>::digits) {
                        std::unreachable();
                }
        }
        return xstd::popcount(ints::detail::low_bits(x, static_cast<std::size_t>(i)));
}

} // namespace xstd

namespace xstd::ranges {

// A word read as a range of one block, under the precondition of the int form.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_rank_one(T x, std::size_t i)
        -> std::size_t
{
        return static_cast<std::size_t>(xstd::bit_rank_one(x, static_cast<int>(i)));
}

// Whole blocks count by their population and the block holding position i by its bits below it.
template<block_range R>
[[nodiscard]] constexpr auto bit_rank_one(R const& blocks, std::size_t i)
        -> std::size_t
{
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const in         = ints::detail::blocks_of(blocks);
        assert(i <= in.size() * digits);
        auto const whole = i / digits;
        auto const rest  = i % digits;
        auto count       = 0UZ;
        for (auto const block : in.first(whole)) {
                count += xstd::ranges::popcount(block);
        }
        return rest == 0UZ ? count : count + xstd::ranges::popcount(ints::detail::low_bits(in[whole], rest));
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_BIT_RANK_ONE_HPP
