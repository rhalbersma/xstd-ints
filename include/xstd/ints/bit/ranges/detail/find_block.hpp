//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_FIND_BLOCK_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_FIND_BLOCK_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <algorithm>                                    // find_if
#include <cstddef>                                      // ptrdiff_t, size_t
#include <functional>                                   // bit_or
#include <iterator>                                     // make_reverse_iterator
#include <numeric>                                      // transform_reduce
#include <span>                                         // span

namespace xstd::ints::detail {

// Blocks or'd together before a search: standard libraries vectorize a reduction, never a search for a predicate.
inline constexpr auto find_block_group = 8UZ;

// The index of the lowest block other than skip, or the size where every block is skip.
template<class Block>
[[nodiscard]] constexpr auto find_first_block_other_than(std::span<Block const> in, Block skip) noexcept(nothrow_const_operators<Block>)
        -> std::size_t
{
        auto const differs = [=](Block block) noexcept(nothrow_const_operators<Block>) -> Block { return static_cast<Block>(block ^ skip); };
        auto lo            = 0UZ;
        for (; lo + find_block_group <= in.size(); lo += find_block_group) {
                auto const first = in.begin() + static_cast<std::ptrdiff_t>(lo);
                if (std::transform_reduce(first, first + static_cast<std::ptrdiff_t>(find_block_group), Block{0}, std::bit_or<>(), differs) != Block{0}) {
                        break;
                }
        }
        auto const found = std::find_if(in.begin() + static_cast<std::ptrdiff_t>(lo), in.end(), [=](Block block) noexcept(nothrow_const_operators<Block>) -> bool { return block != skip; });
        return static_cast<std::size_t>(found - in.begin());
}

// The index of the highest block other than skip, or the size where every block is skip.
template<class Block>
[[nodiscard]] constexpr auto find_last_block_other_than(std::span<Block const> in, Block skip) noexcept(nothrow_const_operators<Block>)
        -> std::size_t
{
        auto const differs = [=](Block block) noexcept(nothrow_const_operators<Block>) -> Block { return static_cast<Block>(block ^ skip); };
        auto hi            = in.size();
        for (; find_block_group <= hi; hi -= find_block_group) {
                auto const last = in.begin() + static_cast<std::ptrdiff_t>(hi);
                if (std::transform_reduce(last - static_cast<std::ptrdiff_t>(find_block_group), last, Block{0}, std::bit_or<>(), differs) != Block{0}) {
                        break;
                }
        }
        auto const found = std::find_if(std::make_reverse_iterator(in.begin() + static_cast<std::ptrdiff_t>(hi)), in.rend(), [=](Block block) noexcept(nothrow_const_operators<Block>) -> bool { return block != skip; });
        return found == in.rend() ? in.size() : static_cast<std::size_t>(in.rend() - found) - 1UZ;
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_RANGES_DETAIL_FIND_BLOCK_HPP
