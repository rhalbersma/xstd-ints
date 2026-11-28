//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_DETAIL_BIT_SELECT_RESULT_HPP
#define XSTD_INTS_BIT_DETAIL_BIT_SELECT_RESULT_HPP

#include <cstddef> // size_t

namespace xstd {

// Where a selection over a range of blocks stopped: at the bit found, or at the range's bit count, short by missing.
struct bit_select_result
{
        std::size_t position;
        std::size_t missing;

        [[nodiscard]] friend auto operator==(bit_select_result const&, bit_select_result const&) -> bool = default;
};

} // namespace xstd

#endif // XSTD_INTS_BIT_DETAIL_BIT_SELECT_RESULT_HPP
