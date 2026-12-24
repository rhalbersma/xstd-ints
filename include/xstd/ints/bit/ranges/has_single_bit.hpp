//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP
#define XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP

#include <xstd/ints/bit/detail/has_single_bit.hpp>     // has_single_bit
#include <xstd/ints/bit/ranges/detail/block_range.hpp> // block_range, blocks_of, nothrow_blocks

namespace xstd::ranges {

// One block holds a single one and every other block holds none.
template<block_range R>
[[nodiscard]] constexpr auto has_single_bit(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> bool
{
        using block_type = ints::detail::block_t<R>;
        auto found       = false;
        for (auto const block : ints::detail::blocks_of(blocks)) {
                if (block != block_type{0}) {
                        if (found or not xstd::has_single_bit(block)) {
                                return false;
                        }
                        found = true;
                }
        }
        return found;
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP
