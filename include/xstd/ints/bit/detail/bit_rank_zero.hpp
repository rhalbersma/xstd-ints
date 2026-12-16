//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BIT_RANK_ZERO_HPP
#define XSTD_INTS_BIT_DETAIL_BIT_RANK_ZERO_HPP

#include <xstd/ints/bit/detail/low_bits.hpp>     // low_bits
#include <xstd/ints/bit/detail/popcount.hpp>     // popcount
#include <xstd/ints/detail/numeric_limits.hpp>   // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp> // unsigned_integer
#include <cassert>                               // assert
#include <cstddef>                               // size_t
#include <utility>                               // unreachable

namespace xstd {

// The zeros of x below position i, as i less its ones, which no complement of a type narrower than int gives.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_rank_zero(T x, int i)
        -> int
{
        assert(0 <= i and i <= numeric_limits<T>::digits);
        // As P3104R6 has it for bit_repeat: a call violating the precondition is no constant expression, NDEBUG or not.
        if consteval {
                if (i < 0 or i > numeric_limits<T>::digits) {
                        std::unreachable();
                }
        }
        return i - xstd::popcount(ints::detail::low_bits(x, static_cast<std::size_t>(i)));
}

} // namespace xstd

#endif // XSTD_INTS_BIT_DETAIL_BIT_RANK_ZERO_HPP
