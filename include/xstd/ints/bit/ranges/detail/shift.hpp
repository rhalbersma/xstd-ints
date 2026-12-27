//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_INTS_BIT_RANGES_DETAIL_SHIFT_HPP
#define XSTD_INTS_BIT_RANGES_DETAIL_SHIFT_HPP

#include <xstd/ints/bit/detail/shift_count.hpp>         // shift_count_t
#include <xstd/ints/bit/ranges/detail/block_range.hpp>  // block_at_bit, max_few_blocks
#include <xstd/ints/detail/integer.hpp>                 // integer
#include <xstd/ints/detail/nothrow_const_operators.hpp> // nothrow_const_operators
#include <xstd/ints/detail/numeric_limits.hpp>          // numeric_limits
#include <xstd/ints/detail/uabs.hpp>                    // uabs
#include <algorithm>                                    // copy, copy_backward, copy_n, fill, min, ranges::copy, rotate_copy, shift_left, shift_right, swap_ranges, transform
#include <array>                                        // array
#include <cstddef>                                      // ptrdiff_t, size_t
#include <iterator>                                     // make_reverse_iterator
#include <numeric>                                      // gcd
#include <ranges>                                       // iota
#include <span>                                         // span
#include <utility>                                      // index_sequence, make_index_sequence, swap

// Out of line, the long forms leave a caller small enough to inline the short ones.
#if defined(_MSC_VER) and not defined(__clang__)
#define XSTD_INTS_NOINLINE [[msvc::noinline]]
#else
#define XSTD_INTS_NOINLINE [[gnu::noinline]]
#endif

namespace xstd::ints::detail {

// GCC 15 at -O3 flags unreachable vector and memmove paths on small fixed arrays as out-of-bounds writes.
#if defined(__GNUC__) and not defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif

// A count's magnitude, capped at the range's bit count: shifting by that many or more leaves nothing either way.
template<integer S>
[[nodiscard]] constexpr auto capped_magnitude(S s, std::size_t bits) noexcept(nothrow_const_operators<S>)
        -> std::size_t
{
        auto const magnitude = xstd::uabs(s);
        using magnitude_type = decltype(magnitude);
        if constexpr (numeric_limits<magnitude_type>::digits > numeric_limits<std::size_t>::digits) {
                return static_cast<std::size_t>(std::min(magnitude, static_cast<magnitude_type>(bits)));
        } else {
                return std::min(static_cast<std::size_t>(magnitude), bits);
        }
}

// A count's magnitude, capped only where wider than size_t: a few fixed blocks read zero past their end, however far.
template<integer S>
[[nodiscard]] constexpr auto saturated_magnitude(S s) noexcept(nothrow_const_operators<S>)
        -> std::size_t
{
        auto const magnitude = xstd::uabs(s);
        using magnitude_type = decltype(magnitude);
        if constexpr (numeric_limits<magnitude_type>::digits > numeric_limits<std::size_t>::digits) {
                return static_cast<std::size_t>(std::min(magnitude, static_cast<magnitude_type>(numeric_limits<std::size_t>::max())));
        } else {
                return static_cast<std::size_t>(magnitude);
        }
}

// Up to this many blocks fixed at compile time shift as straight-line code, with no branch on the count.
inline constexpr auto max_fixed_blocks = 2UZ;

// The block at index i, or zero past the end, where an index below zero has wrapped past it too.
template<std::size_t K, class Block>
[[nodiscard]] constexpr auto block_or_zero(std::span<Block const> in, std::size_t i) noexcept(nothrow_const_operators<Block>)
        -> Block
{
        return i < K ? in[i] : Block{0};
}

// Every block computed before any is written, as a pack that each compiler lays out as K blocks of straight-line code.
template<std::size_t K, class Block, class F>
constexpr auto assign_each_block(std::span<Block> out, F block_at) noexcept(nothrow_const_operators<Block>)
        -> void
{
        auto const blocks = [&]<std::size_t... I>(std::index_sequence<I...>) noexcept(nothrow_const_operators<Block>) -> std::array<Block, K> { return {block_at(I)...}; }(std::make_index_sequence<K>{});
        std::ranges::copy(blocks, out.begin());
}

// Towards the low end by count bits over K blocks, low ones first, leaving nothing where count reaches their width.
template<std::size_t K, class Block>
constexpr auto shift_fixed_right(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        if constexpr (K == 1UZ) {
                // Shifted before the count is tested, so the compilers select a result rather than branch.
                auto const shifted = static_cast<Block>(in[0UZ] >> static_cast<shift_count>(count % digits));
                out[0UZ]           = count < digits ? shifted : Block{0};
        } else {
                auto const blocks   = count / digits;
                auto const bits     = count % digits;
                auto const block_at = [=](std::size_t i) noexcept(nothrow_const_operators<Block>) -> Block {
                        auto const lo = block_or_zero<K>(in, i + blocks);
                        auto const hi = block_or_zero<K>(in, i + blocks + 1UZ);
                        // Two shifts, so a count of whole blocks brings in nothing without a full-width shift.
                        return static_cast<Block>(static_cast<Block>(lo >> static_cast<shift_count>(bits)) | static_cast<Block>(static_cast<Block>(hi << static_cast<shift_count>(1)) << static_cast<shift_count>(digits - 1UZ - bits)));
                };
                assign_each_block<K>(out, block_at);
        }
}

// Towards the high end by count bits over K blocks, high ones first, leaving nothing where count reaches their width.
template<std::size_t K, class Block>
constexpr auto shift_fixed_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        if constexpr (K == 1UZ) {
                // Shifted before the count is tested, so the compilers select a result rather than branch.
                auto const shifted = static_cast<Block>(in[0UZ] << static_cast<shift_count>(count % digits));
                out[0UZ]           = count < digits ? shifted : Block{0};
        } else {
                auto const blocks   = count / digits;
                auto const bits     = count % digits;
                auto const block_at = [=](std::size_t i) noexcept(nothrow_const_operators<Block>) -> Block {
                        auto const hi = block_or_zero<K>(in, i - blocks);
                        auto const lo = block_or_zero<K>(in, i - blocks - 1UZ);
                        // Two shifts, so a count of whole blocks brings in nothing without a full-width shift.
                        return static_cast<Block>(static_cast<Block>(hi << static_cast<shift_count>(bits)) | static_cast<Block>(static_cast<Block>(lo >> static_cast<shift_count>(1)) >> static_cast<shift_count>(digits - 1UZ - bits)));
                };
                assign_each_block<K>(out, block_at);
        }
}

// The longest range of fixed length that shifts left one by one: up to it, the vector form loses at some counts.
inline constexpr auto max_fixed_few_blocks_left = 12UZ;

// Whether the compiler knows a count to be one: GCC then compiles the loop as well as the vector form at any length.
template<integer S>
[[nodiscard]] constexpr auto is_known_one([[maybe_unused]] S s) noexcept(nothrow_const_operators<S>)
        -> bool
{
#if defined(__GNUC__) and not defined(__clang__)
        return __builtin_constant_p(s == S{1}) and s == S{1};
#else
        return false;
#endif
}

// The longest range of fixed length that shifts one by one at every count, either way.
inline constexpr auto max_fixed_one_by_one = 10UZ;

// The longest that goes one by one at some counts, and in a rotation, whose index it wraps by a mask.
inline constexpr auto max_fixed_sometimes_one_by_one = 16UZ;

// Whether the K blocks a range's type fixes shift one by one: up to Always at every count, a few more at some.
template<class Block, std::size_t K, std::size_t Always, integer S>
[[nodiscard]] constexpr auto shifts_one_by_one([[maybe_unused]] S s) noexcept(nothrow_const_operators<S>)
        -> bool
{
        if constexpr (K <= Always) {
                return true;
        } else if constexpr (K <= max_fixed_sometimes_one_by_one) {
                // Moving whole blocks costs the vector form a fill and an unaligned start, which few do not repay.
                return saturated_magnitude(s) >= static_cast<std::size_t>(numeric_limits<Block>::digits);
        } else {
                return false;
        }
}

// Whether a rotation goes block by block: where the type fixes a power of two, wrapping the index is only a mask.
template<std::size_t K>
[[nodiscard]] constexpr auto rotates_one_by_one(std::size_t size) noexcept
        -> bool
{
        return size <= max_few_blocks or K == max_fixed_sometimes_one_by_one;
}

// Towards the low end by count bits, at most the range's, over so few blocks that each is read and written on its own.
template<class Block>
constexpr auto shift_few_right(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        for (auto const i : std::views::iota(0UZ, out.size())) {
                out[i] = block_at_bit(in, (i * digits) + count);
        }
}

// Towards the high end by count bits, at most the range's, over so few blocks that each is read and written on its own.
template<class Block>
constexpr auto shift_few_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const blocks     = count / digits;
        auto const bits       = count % digits;
        for (auto i = out.size() - 1UZ; i < out.size(); --i) {
                if (i < blocks) {
                        out[i] = Block{0};
                } else {
                        auto const high = static_cast<Block>(in[i - blocks] << static_cast<shift_count>(bits));
                        auto const low  = bits == 0UZ or i == blocks ? Block{0} : static_cast<Block>(in[i - blocks - 1UZ] >> static_cast<shift_count>(digits - bits));
                        out[i]          = static_cast<Block>(high | low);
                }
        }
}

// Towards the low end by count bits, at most the range's: each block reads at or above its place, so low ones go first.
template<class Block>
XSTD_INTS_NOINLINE constexpr auto shift_blocks_right(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const size       = in.size();
        auto const blocks     = std::min(count / digits, size);
        auto const bits       = count % digits;
        if (blocks == size) {
                std::fill(out.begin(), out.end(), Block{0});
                return;
        }
        auto const kept = size - blocks;
        if (bits == 0UZ) {
                if (in.data() == out.data()) {
                        std::shift_left(out.begin(), out.end(), static_cast<std::ptrdiff_t>(blocks));
                } else {
                        std::copy(in.begin() + static_cast<std::ptrdiff_t>(blocks), in.end(), out.begin());
                }
        } else {
                auto const up     = digits - bits;
                auto const splice = [=](std::span<Block const> source, std::size_t distance) noexcept(nothrow_const_operators<Block>) -> void {
                        auto const from = source.begin() + static_cast<std::ptrdiff_t>(distance);
                        std::transform(from, source.end() - 1, from + 1, out.begin(), [=](Block lo, Block hi) noexcept(nothrow_const_operators<Block>) -> Block { return static_cast<Block>(static_cast<Block>(lo >> static_cast<shift_count>(bits)) | static_cast<Block>(hi << static_cast<shift_count>(up))); });
                };
                // Both sides read out in place, and zero stays a literal, so Clang needs no runtime overlap check.
                auto const splice_from = [=](std::span<Block const> source) noexcept(nothrow_const_operators<Block>) -> void {
                        if (blocks == 0UZ) {
                                splice(source, 0UZ);
                        } else {
                                splice(source, blocks);
                        }
                };
                if (in.data() == out.data()) {
                        splice_from(out);
                } else {
                        splice_from(in);
                }
                out[kept - 1UZ] = static_cast<Block>(in[size - 1UZ] >> static_cast<shift_count>(bits));
        }
        std::fill(out.begin() + static_cast<std::ptrdiff_t>(kept), out.end(), Block{0});
}

// Towards the high end by count bits, at most the range's: each block reads at or below its place, so high go first.
template<class Block>
XSTD_INTS_NOINLINE constexpr auto shift_blocks_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const size       = in.size();
        auto const blocks     = std::min(count / digits, size);
        auto const bits       = count % digits;
        if (blocks == size) {
                std::fill(out.begin(), out.end(), Block{0});
                return;
        }
        auto const kept = size - blocks;
        if (bits == 0UZ) {
                if (in.data() == out.data()) {
                        std::shift_right(out.begin(), out.end(), static_cast<std::ptrdiff_t>(blocks));
                } else {
                        std::copy(in.begin(), in.begin() + static_cast<std::ptrdiff_t>(kept), out.begin() + static_cast<std::ptrdiff_t>(blocks));
                }
        } else {
                auto const down   = digits - bits;
                auto const splice = [=](std::span<Block const> source, std::size_t distance) noexcept(nothrow_const_operators<Block>) -> void {
                        auto const from = source.end() - static_cast<std::ptrdiff_t>(distance);
                        std::transform(std::make_reverse_iterator(from), std::make_reverse_iterator(source.begin() + 1), std::make_reverse_iterator(from - 1), std::make_reverse_iterator(out.end()), [=](Block hi, Block lo) noexcept(nothrow_const_operators<Block>) -> Block { return static_cast<Block>(static_cast<Block>(hi << static_cast<shift_count>(bits)) | static_cast<Block>(lo >> static_cast<shift_count>(down))); });
                };
                // Both sides read out in place, and zero stays a literal, so Clang needs no runtime overlap check.
                auto const splice_from = [=](std::span<Block const> source) noexcept(nothrow_const_operators<Block>) -> void {
                        if (blocks == 0UZ) {
                                splice(source, 0UZ);
                        } else {
                                splice(source, blocks);
                        }
                };
                if (in.data() == out.data()) {
                        splice_from(out);
                } else {
                        splice_from(in);
                }
                out[blocks] = static_cast<Block>(in[0UZ] << static_cast<shift_count>(bits));
        }
        std::fill(out.begin(), out.begin() + static_cast<std::ptrdiff_t>(blocks), Block{0});
}

// Towards the high end by count bits, below the range's, over so few blocks that each is read and written on its own.
template<class Block>
constexpr auto rotate_few_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const size       = in.size();
        auto const blocks     = count / digits;
        auto const bits       = count % digits;
        if (in.data() != out.data()) {
                for (auto const i : std::views::iota(0UZ, size)) {
                        auto const from = (i + size - blocks) % size;
                        auto const high = static_cast<Block>(in[from] << static_cast<shift_count>(bits));
                        auto const low  = bits == 0UZ ? Block{0} : static_cast<Block>(in[(from + size - 1UZ) % size] >> static_cast<shift_count>(digits - bits));
                        out[i]          = static_cast<Block>(high | low);
                }
        } else {
                // In place the blocks turn by cycles, each index reduced by the size: GCC 15 misreads std::rotate's.
                for (auto const start : std::views::iota(0UZ, std::gcd(size, blocks))) {
                        auto held = out[start];
                        auto at   = start;
                        do {
                                at = (at + blocks) % size;
                                std::swap(held, out[at]);
                        } while (at != start);
                }
                // Then one pass from the top carries the leftover bits across each boundary.
                if (bits != 0UZ) {
                        auto const top = out[size - 1UZ];
                        for (auto i = size - 1UZ; 0UZ < i; --i) {
                                out[i] = static_cast<Block>(static_cast<Block>(out[i] << static_cast<shift_count>(bits)) | static_cast<Block>(out[i - 1UZ] >> static_cast<shift_count>(digits - bits)));
                        }
                        out[0UZ] = static_cast<Block>(static_cast<Block>(out[0UZ] << static_cast<shift_count>(bits)) | static_cast<Block>(top >> static_cast<shift_count>(digits - bits)));
                }
        }
}

// The blocks from middle on come first, by Gries and Mills: the shorter side swaps into place, leaving a shorter turn.
template<class Block>
constexpr auto rotate_blocks(std::span<Block> blocks, std::size_t middle) noexcept(nothrow_const_operators<Block>)
        -> void
{
        // A shorter side of up to this many blocks waits in a buffer while the longer one moves, as in Hinnant's code.
        constexpr auto capacity = 64UZ;
        auto low                = blocks.begin();
        auto pivot              = blocks.begin() + static_cast<std::ptrdiff_t>(middle);
        auto const high         = blocks.end();
        while (pivot != high) {
                auto const left  = pivot - low;
                auto const right = high - pivot;
                if (left <= right) {
                        if (static_cast<std::size_t>(left) <= capacity) {
                                std::array<Block, capacity> buffer; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                                std::copy(low, pivot, buffer.begin());
                                std::copy(pivot, high, low);
                                std::copy_n(buffer.begin(), left, low + right);
                                return;
                        }
                        std::swap_ranges(low, pivot, pivot);
                        low = pivot;
                        pivot += left;
                } else {
                        if (static_cast<std::size_t>(right) <= capacity) {
                                std::array<Block, capacity> buffer; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                                std::copy(pivot, high, buffer.begin());
                                std::copy_backward(low, pivot, high);
                                std::copy_n(buffer.begin(), right, low);
                                return;
                        }
                        std::swap_ranges(pivot, high, low);
                        low += right;
                }
        }
}

// Towards the high end by count bits, below the range's, what leaves the top entering at the bottom.
template<class Block>
XSTD_INTS_NOINLINE constexpr auto rotate_blocks_left(std::span<Block const> in, std::span<Block> out, std::size_t count) noexcept(nothrow_const_operators<Block>)
        -> void
{
        using shift_count     = shift_count_t<Block>;
        constexpr auto digits = static_cast<std::size_t>(numeric_limits<Block>::digits);
        auto const size       = in.size();
        auto const blocks     = count / digits;
        auto const bits       = count % digits;
        if (in.data() == out.data()) {
                rotate_blocks(out, size - blocks);
        } else {
                std::rotate_copy(in.begin(), in.end() - static_cast<std::ptrdiff_t>(blocks), in.end(), out.begin());
        }
        if (bits != 0UZ) {
                auto const down = digits - bits;
                auto const top  = out[size - 1UZ];
                // Top down in place, so each block reads only the unwritten one below it.
                std::transform(std::make_reverse_iterator(out.end()), std::make_reverse_iterator(out.begin() + 1), std::make_reverse_iterator(out.end() - 1), std::make_reverse_iterator(out.end()), [=](Block hi, Block lo) noexcept(nothrow_const_operators<Block>) -> Block { return static_cast<Block>(static_cast<Block>(hi << static_cast<shift_count>(bits)) | static_cast<Block>(lo >> static_cast<shift_count>(down))); });
                out[0UZ] = static_cast<Block>(static_cast<Block>(out[0UZ] << static_cast<shift_count>(bits)) | static_cast<Block>(top >> static_cast<shift_count>(down)));
        }
}

// Towards the high end over a range whose type fixes no length, or the other way for a negative count.
template<class Block, integer S>
constexpr auto shift_left(std::span<Block const> in, std::span<Block> out, S s) noexcept(nothrow_const_operators<Block> and nothrow_const_operators<S>)
        -> void
{
        // Only an optimizer knows a count, so an unoptimized build never gets here.
        if (is_known_one(s)) {                // GCOVR_EXCL_LINE
                shift_few_left(in, out, 1UZ); // GCOVR_EXCL_LINE
                return;                       // GCOVR_EXCL_LINE
        }
        // The short lengths fall through: each test they would branch on costs them a cycle.
        if (in.size() == 1UZ) [[unlikely]] {
                auto const magnitude = saturated_magnitude(s);
                if (s < S{0}) {
                        shift_fixed_right<1UZ>(in, out, magnitude);
                } else {
                        shift_fixed_left<1UZ>(in, out, magnitude);
                }
                return;
        }
        auto const count = capped_magnitude(s, in.size() * static_cast<std::size_t>(numeric_limits<Block>::digits));
        if (max_few_blocks < in.size()) [[unlikely]] {
                if (s < S{0}) {
                        shift_blocks_right(in, out, count);
                } else {
                        shift_blocks_left(in, out, count);
                }
        } else if (s < S{0}) {
                shift_few_right(in, out, count);
        } else {
                shift_few_left(in, out, count);
        }
}

// Towards the low end over a range whose type fixes no length, or the other way for a negative count.
template<class Block, integer S>
constexpr auto shift_right(std::span<Block const> in, std::span<Block> out, S s) noexcept(nothrow_const_operators<Block> and nothrow_const_operators<S>)
        -> void
{
        // The short lengths fall through: each test they would branch on costs them a cycle.
        if (in.size() == 1UZ) [[unlikely]] {
                auto const magnitude = saturated_magnitude(s);
                if (s < S{0}) {
                        shift_fixed_left<1UZ>(in, out, magnitude);
                } else {
                        shift_fixed_right<1UZ>(in, out, magnitude);
                }
                return;
        }
        auto const count = capped_magnitude(s, in.size() * static_cast<std::size_t>(numeric_limits<Block>::digits));
        if (max_few_blocks < in.size()) [[unlikely]] {
                if (s < S{0}) {
                        shift_blocks_left(in, out, count);
                } else {
                        shift_blocks_right(in, out, count);
                }
        } else if (s < S{0}) {
                shift_few_left(in, out, count);
        } else {
                shift_few_right(in, out, count);
        }
}

#if defined(__GNUC__) and not defined(__clang__)
#pragma GCC diagnostic pop
#endif

} // namespace xstd::ints::detail

#undef XSTD_INTS_NOINLINE

#endif // XSTD_INTS_BIT_RANGES_DETAIL_SHIFT_HPP
