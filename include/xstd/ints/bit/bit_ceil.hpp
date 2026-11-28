//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_CEIL_HPP
#define XSTD_INTS_BIT_BIT_CEIL_HPP

#include <xstd/ints/detail/bit_width.hpp>              // bit_width
#include <xstd/ints/detail/numeric_limits.hpp>         // numeric_limits
#include <xstd/ints/detail/shift_count.hpp>            // shift_count_t
#include <xstd/ints/detail/unsigned_integer.hpp>       // unsigned_integer
#include <bit>                                         // bit_ceil
#include <cassert>                                     // assert
#include <utility>                                     // cmp_greater_equal, cmp_less, unreachable
#include <xstd/ints/bit/detail/block_range.hpp>        // aliases_exactly_or_not_at_all, block_digits, block_output_range, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/countl_zero_blocks.hpp> // countl_zero
#include <algorithm>                                   // fill
#include <cstddef>                                     // size_t
#include <ranges>                                      // data, size
#include <span>                                        // span

// [bit.pow.two]'s bit_ceil over every unsigned integer xstd knows: a narrow contract, so not noexcept.
namespace xstd {

// Constrained on the call, so constraint and body cannot drift: std::unsigned_integral admits what <bit> refuses.
template<class T>
        requires requires (T x) { std::bit_ceil(x); }
[[nodiscard]] constexpr auto bit_ceil(T x)
        -> T
{
        return std::bit_ceil(x);
}

// The lowest power of two not below x, which the width must hold.
template<unsigned_integer T>
        requires (not requires (T x) { std::bit_ceil(x); })
[[nodiscard]] constexpr auto bit_ceil(T x)
        -> T
{
        // Zero and one share the empty width; LLVM 18 turns a select on x <= 1 into a power-of-two mask.
        // Bound by reference: Clang 19 crashes emitting a const local _BitInt over 128 bits.
        auto const& below   = x == T{0} ? x : static_cast<T>(x - T{1});
        auto const exponent = xstd::bit_width(below);
        assert(std::cmp_less(exponent, numeric_limits<T>::digits));
        // [bit.pow.two]: a call violating the precondition is not a core constant expression, NDEBUG or not.
        if consteval {
                if (std::cmp_greater_equal(exponent, numeric_limits<T>::digits)) {
                        std::unreachable();
                }
        }
        return static_cast<T>(T{1} << static_cast<ints::detail::shift_count_t<T>>(exponent));
}

// The lowest power of two not below the range read as one wide value, which must fit the range.
template<ints::detail::block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_ceil(R const& blocks, Out&& out)
        -> void
{
        using block_type      = ints::detail::block_t<R>;
        using shift_count     = ints::detail::shift_count_t<block_type>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const in         = ints::detail::blocks_of(blocks);
        auto const to         = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        // Read before the output is cleared, which may be the input.
        auto const width = (in.size() * digits) - xstd::countl_zero(blocks);
        auto exponent    = 0UZ;
        if (width != 0UZ) {
                // A power of two is its own ceiling: its top block holds one bit and every block below it none.
                auto const top = (width - 1UZ) / digits;
                auto single    = static_cast<block_type>(in[top] & static_cast<block_type>(in[top] - block_type{1})) == block_type{0};
                for (auto const block : in.first(top)) {
                        single = single and block == block_type{0};
                }
                exponent = single ? width - 1UZ : width;
        }
        assert(exponent < in.size() * digits);
        std::ranges::fill(to, block_type{0});
        to[exponent / digits] = static_cast<block_type>(block_type{1} << static_cast<shift_count>(exponent % digits));
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_CEIL_HPP
