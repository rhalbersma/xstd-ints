//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_SELECT_ZERO_HPP
#define XSTD_INTS_BIT_DETAIL_SELECT_ZERO_HPP

#include <xstd/ints/bit/detail/intrinsic/bmi2.hpp>        // IWYU pragma: keep; XSTD_INTS_HAS_FAST_BMI2, read only by the preprocessor
#include <xstd/ints/bit/detail/intrinsic/select_zero.hpp> // IWYU pragma: keep; select_zero, where the target makes PDEP fast
#include <xstd/ints/bit/detail/portable/select_zero.hpp>  // select_zero_by_broadword
#include <cstddef>                                        // size_t

namespace xstd::ints::detail {

// The hardware instruction at run time where the target makes it fast, the portable kernel everywhere else.
[[nodiscard]] constexpr auto select_zero(std::size_t x, unsigned k) noexcept
        -> unsigned
{
#ifdef XSTD_INTS_HAS_FAST_BMI2
        if consteval {
                return portable::select_zero_by_broadword(x, k);
        } else {
                return intrinsic::select_zero(x, k);
        }
#else
        return portable::select_zero_by_broadword(x, k);
#endif
}

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_SELECT_ZERO_HPP
