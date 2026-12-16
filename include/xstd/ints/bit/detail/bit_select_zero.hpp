//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BIT_SELECT_ZERO_HPP
#define XSTD_INTS_BIT_DETAIL_BIT_SELECT_ZERO_HPP

#include <xstd/ints/bit/detail/block_width.hpp>  // block_width
#include <xstd/ints/bit/detail/popcount.hpp>     // popcount
#include <xstd/ints/bit/detail/select_zero.hpp>  // select_zero
#include <xstd/ints/bit/detail/shift_count.hpp>  // shift_count_t
#include <xstd/ints/detail/numeric_limits.hpp>   // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp> // unsigned_integer
#include <bit>                                   // popcount
#include <cassert>                               // assert
#include <cstddef>                               // size_t
#include <utility>                               // unreachable

namespace xstd {

template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_select_zero(T x, int k)
        -> int
{
        // The zeros of x, a count that the complement of a type narrower than int would not give.
        auto const zeros = numeric_limits<T>::digits - xstd::popcount(x);
        assert(0 <= k and k < zeros);
        // As P3104R6 has it for bit_repeat: a call violating the precondition is no constant expression, NDEBUG or not.
        if consteval {
                if (k < 0 or k >= zeros) {
                        std::unreachable();
                }
        }
        if constexpr (numeric_limits<T>::digits <= ints::detail::block_width) {
                return static_cast<int>(ints::detail::select_zero(static_cast<std::size_t>(x), static_cast<unsigned>(k)));
        } else {
                // Whole blocks are skipped by their zeros until the k-th zero lies in the current block.
                using shift_count = ints::detail::shift_count_t<T>;
                constexpr auto N  = shift_count{numeric_limits<T>::digits};
                constexpr auto L  = shift_count{ints::detail::block_width};
                // By the precondition the k-th zero lies below the top block's padding once lower blocks are skipped.
                constexpr auto top = static_cast<shift_count>((N - 1) / L * L);
                auto rank          = static_cast<unsigned>(k);
                auto offset        = shift_count{0};
                auto block         = static_cast<std::size_t>(x);
                auto block_zeros   = static_cast<unsigned>(std::popcount(~block));
                while (offset < top and rank >= block_zeros) {
                        rank -= block_zeros;
                        offset += L;
                        block       = static_cast<std::size_t>(x >> offset);
                        block_zeros = static_cast<unsigned>(std::popcount(~block));
                }
                return static_cast<int>(offset) + static_cast<int>(ints::detail::select_zero(block, rank));
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_DETAIL_BIT_SELECT_ZERO_HPP
