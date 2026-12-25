//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_COUNTL_ZERO_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_COUNTL_ZERO_HPP

#include <xstd/ints/bit/detail/countl_zero.hpp>         // countl_zero
#include <xstd/ints/bit/ranges/detail/block_range.hpp>  // block_digits, block_range, block_t, blocks_of, nothrow_blocks
#include <xstd/ints/bit/ranges/detail/skip_blocks.hpp>  // skip_blocks
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cstddef>                                      // size_t

namespace xstd::ranges {

// A word read as a range of one block.
template<unsigned_integer T>
[[nodiscard]] constexpr auto countl_zero(T x) noexcept(nothrow_const_operators<T>)
        -> std::size_t
{
        return static_cast<std::size_t>(xstd::countl_zero(x));
}

// The highest block holding a one decides, its leading zeros counted down from the top of the range.
template<block_range R>
[[nodiscard]] constexpr auto countl_zero(R const& blocks) noexcept(ints::detail::nothrow_blocks<R>)
        -> std::size_t
{
        using block_type      = ints::detail::block_t<R>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const span       = ints::detail::blocks_of(blocks);
        auto const skipped    = ints::detail::skip_blocks(span.rbegin(), span.rend(), block_type{0});
        auto count            = skipped * digits;
        for (auto i = span.size() - 1UZ - skipped; i < span.size(); --i) {
                if (span[i] != block_type{0}) {
                        return count + xstd::ranges::countl_zero(span[i]);
                }
                count += digits;
        }
        return count;
}

} // namespace xstd::ranges

#endif // XSTD_INTS_BIT_RANGES_DETAIL_COUNTL_ZERO_HPP
