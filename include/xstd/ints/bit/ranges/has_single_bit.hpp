//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP
#define XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP

#include <xstd/ints/bit/detail/has_single_bit.hpp>     // has_single_bit
#include <xstd/ints/bit/ranges/detail/block_range.hpp> // block_range, block_t, blocks_of, nothrow_blocks
#include <xstd/ints/bit/ranges/detail/find_block.hpp>  // find_first_block_other_than

namespace xstd::ranges {

// One block holds a single one and every other block holds none.
template<block_range R>
[[nodiscard]] constexpr auto has_single_bit(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> bool
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const i     = ints::detail::find_first_block_other_than(in, block_type{0});
        return i < in.size() and xstd::has_single_bit(in[i]) and ints::detail::find_first_block_other_than(in.subspan(i + 1UZ), block_type{0}) == in.size() - i - 1UZ;
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_HAS_SINGLE_BIT_HPP
