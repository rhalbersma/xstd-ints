//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_PORTABLE_BLOCK_SELECT_ZERO_HPP
#define XSTD_INTS_BIT_DETAIL_PORTABLE_BLOCK_SELECT_ZERO_HPP

#include <xstd/ints/bit/detail/portable/block_select_one.hpp> // block_select_one_by_broadword
#include <cstddef>                                            // size_t

namespace xstd::ints::detail::portable {

// The k-th zero of x is the k-th one of its complement, so one table of byte selections serves both.
[[nodiscard]] constexpr auto block_select_zero_by_broadword(std::size_t x, unsigned k) noexcept
        -> unsigned
{
        return block_select_one_by_broadword(~x, k);
}

} // namespace xstd::ints::detail::portable

#endif // XSTD_INTS_BIT_DETAIL_PORTABLE_BLOCK_SELECT_ZERO_HPP
