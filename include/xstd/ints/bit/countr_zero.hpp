//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_COUNTR_ZERO_HPP
#define XSTD_INTS_BIT_COUNTR_ZERO_HPP

#include <xstd/ints/bit/detail/block_range.hpp> // block_digits, block_range, blocks_of, nothrow_blocks
#include <xstd/ints/detail/countr_zero.hpp>     // IWYU pragma: export; countr_zero
#include <cstddef>                              // size_t

namespace xstd {

// The lowest block holding a one decides, its trailing zeros counted up from its offset.
template<ints::detail::block_range R>
[[nodiscard]] constexpr auto countr_zero(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> std::size_t
{
        using block_type      = ints::detail::block_t<R>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto count            = 0UZ;
        for (auto const block : ints::detail::blocks_of(blocks)) {
                if (block != block_type{0}) {
                        return count + xstd::countr_zero(block);
                }
                count += digits;
        }
        return count;
}

} // namespace xstd

#endif // XSTD_INTS_BIT_COUNTR_ZERO_HPP
