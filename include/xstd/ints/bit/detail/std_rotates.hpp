//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_STD_ROTATES_HPP
#define XSTD_INTS_BIT_DETAIL_STD_ROTATES_HPP

#include <xstd/ints/detail/numeric_limits.hpp> // numeric_limits
#include <bit>                                 // has_single_bit, rotl, rotr

namespace xstd::ints::detail {

// Clang's backend aborts on a rotate wider than 128 bits that is no power of two wide (llvm/llvm-project#230366).
template<class T>
inline constexpr auto clang_cannot_rotate =
#ifdef __clang__
        numeric_limits<T>::digits > 128 and not std::has_single_bit(static_cast<unsigned>(numeric_limits<T>::digits));
#else
        false;
#endif

// Constrained on the call, so constraint and body cannot drift: std::unsigned_integral admits what <bit> refuses.
template<class T>
inline constexpr auto std_rotates_left = requires (T x, int s) { std::rotl(x, s); } and not clang_cannot_rotate<T>;

template<class T>
inline constexpr auto std_rotates_right = requires (T x, int s) { std::rotr(x, s); } and not clang_cannot_rotate<T>;

} // namespace xstd::ints::detail

#endif // XSTD_INTS_BIT_DETAIL_STD_ROTATES_HPP
