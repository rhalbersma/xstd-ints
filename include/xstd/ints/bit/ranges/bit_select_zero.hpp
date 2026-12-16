//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_BIT_SELECT_ZERO_HPP
#define XSTD_INTS_BIT_RANGES_BIT_SELECT_ZERO_HPP

#include <xstd/ints/bit/detail/bit_select_result.hpp>  // bit_select_result
#include <xstd/ints/bit/detail/bit_select_zero.hpp>    // bit_select_zero
#include <xstd/ints/bit/ranges/detail/block_range.hpp> // block_digits, block_range, blocks_of
#include <xstd/ints/bit/ranges/detail/popcount.hpp>    // ranges::popcount
#include <xstd/ints/detail/unsigned_integer.hpp>       // unsigned_integer
#include <cstddef>                                     // size_t

namespace xstd::ranges {

// A word read as a range of one block, under the precondition of the int form.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_select_zero(T x, std::size_t k)
        -> std::size_t
{
        return static_cast<std::size_t>(xstd::bit_select_zero(x, static_cast<int>(k)));
}

// Whole blocks are skipped by their zeros; a range holding too few answers its bit count and how many it was short.
template<block_range R>
[[nodiscard]] constexpr auto bit_select_zero(R const& blocks, std::size_t k)
        -> bit_select_result
{
        constexpr auto digits = ints::detail::block_digits<R>;
        auto offset           = 0UZ;
        for (auto const block : ints::detail::blocks_of(blocks)) {
                auto const count = digits - xstd::ranges::popcount(block);
                if (k < count) {
                        return {.position = offset + xstd::ranges::bit_select_zero(block, k), .missing = 0UZ};
                }
                k -= count;
                offset += digits;
        }
        return {.position = offset, .missing = k + 1UZ};
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_BIT_SELECT_ZERO_HPP
