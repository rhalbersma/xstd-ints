//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_DETAIL_BLOCK_RANGE_HPP
#define XSTD_INTS_DETAIL_BLOCK_RANGE_HPP

#include <xstd/ints/detail/unsigned_integer.hpp> // unsigned_integer
#include <ranges>                                // contiguous_range, range_reference_t, range_value_t, sized_range
#include <type_traits>                           // is_volatile_v, remove_reference_t

namespace xstd {

// Blocks in memory order, read as one wide unsigned integer: block 0 least significant, its low bit first.
template<class R>
concept block_range =
        std::ranges::contiguous_range<R> and std::ranges::sized_range<R> and
        unsigned_integer<std::ranges::range_value_t<R>> and
        // A span over device registers: each block is read once and merged, where volatile asks for every access.
        (not std::is_volatile_v<std::remove_reference_t<std::ranges::range_reference_t<R>>>);

} // namespace xstd

#endif // XSTD_INTS_DETAIL_BLOCK_RANGE_HPP
