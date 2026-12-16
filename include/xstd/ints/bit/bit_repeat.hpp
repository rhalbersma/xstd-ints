//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_REPEAT_HPP
#define XSTD_INTS_BIT_BIT_REPEAT_HPP

#include <xstd/ints/bit/detail/block_output_range.hpp> // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/detail/block_range.hpp>        // block_at_bit, block_digits, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/shift_count.hpp>        // shift_count_t
#include <xstd/ints/bit/detail/std_permutes_bits.hpp>  // XSTD_HAS_STD_BIT_PERMUTATIONS, std_permutes_bits
#include <xstd/ints/detail/numeric_limits.hpp>         // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp>       // unsigned_integer
#include <algorithm>                                   // min
#include <bit>                                         // IWYU pragma: keep; bit_repeat, where the standard library ships it
#include <cassert>                                     // assert
#include <cstddef>                                     // size_t
#include <ranges>                                      // data, iota, size
#include <span>                                        // span
#include <utility>                                     // unreachable

// P3104R5's bit_repeat, over every unsigned integer xstd knows: a narrow contract, so not noexcept.
namespace xstd {

#ifdef XSTD_HAS_STD_BIT_PERMUTATIONS

template<class T>
        requires ints::detail::std_permutes_bits<T>
[[nodiscard]] constexpr auto bit_repeat(T x, int l)
        -> T
{
        return std::bit_repeat(x, l);
}

#endif

// The pattern doubles until it fills the width, each copy landing a whole number of periods above the last.
template<unsigned_integer T>
        requires (not ints::detail::std_permutes_bits<T>)
[[nodiscard]] constexpr auto bit_repeat(T x, int l)
        -> T
{
        assert(l > 0);
        // P3104R6 [bit.permute]: a call violating the precondition is not a core constant expression, NDEBUG or not.
        if consteval {
                if (l <= 0) {
                        std::unreachable();
                }
        }
        using shift_count = ints::detail::shift_count_t<T>;
        constexpr auto N  = shift_count{numeric_limits<T>::digits};
        auto const period = static_cast<shift_count>(l);
        // One named result on every path, so a class-type T returned in memory, as on i686, is never copied out.
        auto result = x;
        if (period < N) {
                result = static_cast<T>(x & static_cast<T>(numeric_limits<T>::max() >> (N - period)));
                for (auto filled = period; filled < N; filled += filled) {
                        result = static_cast<T>(result | static_cast<T>(result << filled));
                }
        }
        return result;
}

// The low l bits of the range, repeated up the output, which may be the input: those bits are never rewritten.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_repeat(R const& blocks, std::size_t l, Out&& out)
        -> void
{
        using block_type      = ints::detail::block_t<R>;
        using shift_count     = ints::detail::shift_count_t<block_type>;
        constexpr auto digits = ints::detail::block_digits<R>;
        auto const in         = ints::detail::blocks_of(blocks);
        auto const to         = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(0UZ < l and in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        auto const period = std::min(l, in.size() * digits);
        auto at           = 0UZ;
        for (auto const i : std::views::iota(0UZ, to.size())) {
                auto block = block_type{0};
                for (auto filled = 0UZ; filled < digits;) {
                        // As many bits as the period still has from here and the block still takes.
                        auto const take  = std::min(period - at, digits - filled);
                        auto const piece = ints::detail::block_at_bit(in, at);
                        auto const kept  = take == digits ? piece : static_cast<block_type>(piece & static_cast<block_type>(static_cast<block_type>(block_type{1} << static_cast<shift_count>(take)) - block_type{1}));
                        block            = static_cast<block_type>(block | static_cast<block_type>(kept << static_cast<shift_count>(filled)));
                        filled += take;
                        at = (at + take) % period;
                }
                to[i] = block;
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_REPEAT_HPP
