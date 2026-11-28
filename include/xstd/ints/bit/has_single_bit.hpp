//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_HAS_SINGLE_BIT_HPP
#define XSTD_INTS_BIT_HAS_SINGLE_BIT_HPP

#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // has_single_bit
#include <xstd/ints/bit/detail/block_range.hpp>         // block_digits, block_range, blocks_of, nothrow_blocks
#include <cstddef>                                      // size_t

// [bit.pow.two]'s has_single_bit over every unsigned integer xstd knows.
namespace xstd {

// Constrained on the call, so constraint and body cannot drift: std::unsigned_integral admits what <bit> refuses.
template<class T>
        requires requires (T x) { std::has_single_bit(x); }
[[nodiscard]] constexpr auto has_single_bit(T x) noexcept
        -> bool
{
        return std::has_single_bit(x);
}

// Clearing the lowest one leaves nothing exactly when it was the only one.
template<unsigned_integer T>
        requires (not requires (T x) { std::has_single_bit(x); })
[[nodiscard]] constexpr auto has_single_bit(T x) noexcept(nothrow_const_operators<T>)
        -> bool
{
        return x != T{0} and static_cast<T>(x & static_cast<T>(x - T{1})) == T{0};
}

// One block holds a single one and every other block holds none.
template<ints::detail::block_range R>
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

} // namespace xstd

#endif // XSTD_INTS_BIT_HAS_SINGLE_BIT_HPP
