//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_SKIP_BLOCKS_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_SKIP_BLOCKS_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <algorithm>                                    // transform
#include <array>                                        // array
#include <cstddef>                                      // size_t
#include <iterator>                                     // random_access_iterator
#include <numeric>                                      // accumulate

namespace xstd::ints::detail {

// A number of blocks, in whole groups, that lead [first, last) and equal same: the search for another starts past them.
template<std::random_access_iterator I, class Block>
[[nodiscard]] constexpr auto skip_blocks(I const& first, I const& last, Block same) noexcept(nothrow_const_operators<Block>)
        -> std::size_t
{
        // Standard libraries vectorize no search, but a transform of a fixed group and its accumulation.
        constexpr auto group = 16;
        auto it              = first;
        if (last - it >= group and *it == same) {
                do {
                        std::array<Block, group> differences; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                        std::transform(it, it + group, differences.begin(), [=](Block block) -> Block { return static_cast<Block>(block ^ same); });
                        if (std::accumulate(differences.begin(), differences.end(), Block{0}, [](Block lhs, Block rhs) -> Block { return static_cast<Block>(lhs | rhs); }) != Block{0}) {
                                break;
                        }
                        it += group;
                } while (last - it >= group);
        }
        return static_cast<std::size_t>(it - first);
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_RANGES_DETAIL_SKIP_BLOCKS_HPP
