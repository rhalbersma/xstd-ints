//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_POPCOUNT_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_POPCOUNT_HPP

#include <xstd/ints/bit/detail/popcount.hpp>            // popcount
#include <xstd/ints/bit/ranges/detail/block_range.hpp>  // block_range, blocks_of, nothrow_blocks
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cstddef>                                      // size_t

namespace xstd::ranges {

// A word read as a range of one block.
template<unsigned_integer T>
[[nodiscard]] constexpr auto popcount(T x) noexcept(nothrow_const_operators<T>)
        -> std::size_t
{
        return static_cast<std::size_t>(xstd::popcount(x));
}

// Each block's population, summed.
template<block_range R>
[[nodiscard]] constexpr auto popcount(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> std::size_t
{
        auto count = 0UZ;
        for (auto const block : ints::detail::blocks_of(blocks)) {
                count += xstd::ranges::popcount(block);
        }
        return count;
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_DETAIL_POPCOUNT_HPP
