//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_DETAIL_UABS_HPP
#define XSTD_INTS_DETAIL_UABS_HPP

#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/is_unsigned.hpp>             // is_unsigned_v
#include <xstd/ints/detail/make_unsigned.hpp>           // make_unsigned_t
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/promoted.hpp>                // promoted_t

namespace xstd {

// P4247's uabs: abs without its undefined MIN, in the unsigned counterpart of the type abs gives.
template<integer I>
[[nodiscard]] constexpr auto uabs(I x) noexcept(nothrow_const_operators<I>)
        -> make_unsigned_t<promoted_t<I>>
{
        using U = make_unsigned_t<promoted_t<I>>;
        // An unsigned type is its own magnitude, whether or not it promotes to int.
        if constexpr (is_unsigned_v<I>) {
                return x;
        } else {
                // Two statements: a Debug div asserts through here, and each spends a step of a constant evaluation.
                auto const u = static_cast<U>(static_cast<promoted_t<I>>(x));
                // At zero both arms give zero, so < and <= are the same test.
                return x < static_cast<I>(0) ? static_cast<U>(static_cast<U>(0) - u) : u; // mull-ignore: cxx_lt_to_le
        }
}

} // namespace xstd

#endif // XSTD_INTS_DETAIL_UABS_HPP
