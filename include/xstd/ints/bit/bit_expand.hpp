//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_EXPAND_HPP
#define XSTD_INTS_BIT_BIT_EXPAND_HPP

#include <xstd/ints/bit/detail/block_expand.hpp>        // block_expand
#include <xstd/ints/bit/detail/block_output_range.hpp>  // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/detail/block_range.hpp>         // block_at_bit, block_range, block_t, blocks_of
#include <xstd/ints/bit/detail/block_width.hpp>         // block_width
#include <xstd/ints/bit/detail/popcount_blocks.hpp>     // ranges::popcount
#include <xstd/ints/bit/detail/shift_count.hpp>         // shift_count_t
#include <xstd/ints/bit/detail/std_permutes_bits.hpp>   // XSTD_HAS_STD_BIT_COMPRESS, std_compresses_bits
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <bit>                                          // bit_expand, popcount
#include <cassert>                                      // assert
#include <concepts>                                     // same_as
#include <cstddef>                                      // size_t
#include <ranges>                                       // data, iota, size
#include <span>                                         // span

// P3104R5's bit_expand, over every unsigned integer xstd knows.
namespace xstd {

#ifdef XSTD_HAS_STD_BIT_COMPRESS

template<class T>
        requires ints::detail::std_compresses_bits<T>
[[nodiscard]] constexpr auto bit_expand(T src, T mask) noexcept
        -> T
{
        return std::bit_expand(src, mask);
}

#endif

// Each block of the mask is expanded on its own, drawing on the bits of src the blocks below it left unconsumed.
template<unsigned_integer T>
        requires (not ints::detail::std_compresses_bits<T>)
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): P3104's signature, the source and then the mask
[[nodiscard]] constexpr auto bit_expand(T src, T mask) noexcept(nothrow_const_operators<T>)
        -> T
{
        using shift_count = ints::detail::shift_count_t<T>;
        constexpr auto N  = shift_count{numeric_limits<T>::digits};
        constexpr auto L  = shift_count{ints::detail::block_width};
        auto dst          = T{0};
        auto consumed     = shift_count{0};
        for (auto k = shift_count{0}; k < N; k += L) {
                // Both kept std::size_t until shifted: Clang 19 crashes emitting a const local _BitInt over 128 bits.
                auto const mask_block = static_cast<std::size_t>(mask >> k);
                auto const deposited  = ints::detail::block_expand(static_cast<std::size_t>(src >> consumed), mask_block);
                dst                   = static_cast<T>(dst | static_cast<T>(static_cast<T>(deposited) << k));
                consumed += static_cast<shift_count>(std::popcount(mask_block));
        }
        return dst;
}

// Each block draws its bits from where the lower blocks stopped, from the top down where the output is the source.
template<block_range R, block_range M, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
        requires std::same_as<ints::detail::block_t<R>, ints::detail::block_t<M>>
constexpr auto bit_expand(R const& src, M const& mask, Out&& out)
        -> void
{
        using block_type   = ints::detail::block_t<R>;
        auto const from    = ints::detail::blocks_of(src);
        auto const through = ints::detail::blocks_of(mask);
        auto const to      = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(from.size() == through.size() and from.size() == to.size());
        assert(ints::detail::aliases_exactly_or_not_at_all(from, to) and ints::detail::aliases_exactly_or_not_at_all(through, to));
        if (from.data() == to.data()) {
                // A block reads at or below its own place, so writing from the top overwrites no bit still to be read.
                auto consumed = 0UZ;
                for (auto const block : through) {
                        consumed += xstd::ranges::popcount(block);
                }
                for (auto i = to.size() - 1UZ; i < to.size(); --i) {
                        auto const mask_block = through[i];
                        consumed -= xstd::ranges::popcount(mask_block);
                        to[i] = xstd::bit_expand(ints::detail::block_at_bit(from, consumed), mask_block);
                }
        } else {
                auto consumed = 0UZ;
                for (auto const i : std::views::iota(0UZ, to.size())) {
                        auto const mask_block = through[i];
                        to[i]                 = xstd::bit_expand(ints::detail::block_at_bit(from, consumed), mask_block);
                        consumed += xstd::ranges::popcount(mask_block);
                }
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_EXPAND_HPP
