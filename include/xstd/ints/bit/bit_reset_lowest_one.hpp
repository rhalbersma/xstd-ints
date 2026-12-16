//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_BIT_RESET_LOWEST_ONE_HPP
#define XSTD_INTS_BIT_BIT_RESET_LOWEST_ONE_HPP

#include <xstd/ints/bit/detail/block_output_range.hpp>  // aliases_exactly_or_not_at_all, block_output_range
#include <xstd/ints/bit/detail/block_range.hpp>         // block_range, block_t, blocks_of
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/unsigned_integer.hpp>        // unsigned_integer
#include <cassert>                                      // assert
#include <ranges>                                       // data, iota, size
#include <span>                                         // span

namespace xstd {

// x without its lowest one, as BLSR computes it, and zero for zero.
template<unsigned_integer T>
[[nodiscard]] constexpr auto bit_reset_lowest_one(T x) noexcept(nothrow_const_operators<T>)
        -> T
{
        return static_cast<T>(x & static_cast<T>(x - T{1}));
}

// The lowest one of the range read as one wide value is cleared, in the first block that has a one.
template<block_range R, ints::detail::block_output_range<ints::detail::block_t<R>> Out>
constexpr auto bit_reset_lowest_one(R const& blocks, Out&& out)
        -> void
{
        using block_type = ints::detail::block_t<R>;
        auto const in    = ints::detail::blocks_of(blocks);
        auto const to    = std::span<block_type>(std::ranges::data(out), std::ranges::size(out));
        assert(in.size() == to.size() and ints::detail::aliases_exactly_or_not_at_all(in, to));
        // Each block is read before it is written, so the output may be the input.
        // The wide x & (x - 1): the borrow passes through every zero block and is spent on the first one.
        auto borrow = block_type{1};
        for (auto const i : std::views::iota(0UZ, to.size())) {
                auto const block = in[i];
                to[i]            = static_cast<block_type>(block & static_cast<block_type>(block - borrow));
                borrow           = static_cast<block_type>(borrow & static_cast<block_type>(block == block_type{0}));
        }
}

} // namespace xstd

#endif // XSTD_INTS_BIT_BIT_RESET_LOWEST_ONE_HPP
