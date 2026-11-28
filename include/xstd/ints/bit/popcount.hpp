//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_POPCOUNT_HPP
#define XSTD_INTS_BIT_POPCOUNT_HPP

#include <xstd/ints/detail/popcount.hpp>        // IWYU pragma: export; popcount
#include <xstd/ints/bit/detail/block_range.hpp> // block_digits, block_range, blocks_of, nothrow_blocks
#include <cstddef>                              // size_t

namespace xstd {

// Each block's population, summed.
template<ints::detail::block_range R>
[[nodiscard]] constexpr auto popcount(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> std::size_t
{
        auto count = 0UZ;
        for (auto const block : ints::detail::blocks_of(blocks)) {
                count += xstd::popcount(block);
        }
        return count;
}

} // namespace xstd

#endif // XSTD_INTS_BIT_POPCOUNT_HPP
