# Ranges of blocks

Every function of [`<xstd/ints/bit.hpp>`](index.md) but `bit_select_result` has an overload over a range of blocks in
`xstd::ranges`, declared in a header of its own name under `<xstd/ints/bit/ranges/>`, as `ranges::rotl` is in
`<xstd/ints/bit/ranges/rotl.hpp>`, and `<xstd/ints/bit/ranges.hpp>` declares them all. An xstd extension: the standard's `<bit>` takes one integer. The counts,
`bit_width`, the selects and the ranks also take one word, read as a range of one block, and count in `size_t`.

```cpp
namespace xstd::ranges {
  // counting, and the width
  template<block_range R> constexpr auto popcount(R const& blocks) noexcept(see below) -> size_t;
  template<block_range R> constexpr auto countl_zero(R const& blocks) noexcept(see below) -> size_t;
  template<block_range R> constexpr auto countl_one(R const& blocks) noexcept(see below) -> size_t;
  template<block_range R> constexpr auto countr_zero(R const& blocks) noexcept(see below) -> size_t;
  template<block_range R> constexpr auto countr_one(R const& blocks) noexcept(see below) -> size_t;
  template<block_range R> constexpr auto bit_width(R const& blocks) noexcept(see below) -> size_t;

  // selecting and ranking
  template<block_range R> constexpr auto bit_select_one(R const& blocks, size_t k) -> bit_select_result;
  template<block_range R> constexpr auto bit_select_zero(R const& blocks, size_t k) -> bit_select_result;
  template<block_range R> constexpr auto bit_rank_one(R const& blocks, size_t i) -> size_t;
  template<block_range R> constexpr auto bit_rank_zero(R const& blocks, size_t i) -> size_t;

  // one word, read as a range of one block
  template<unsigned_integer T> constexpr auto popcount(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto countl_zero(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto countl_one(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto countr_zero(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto countr_one(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto bit_width(T x) noexcept(see below) -> size_t;
  template<unsigned_integer T> constexpr auto bit_select_one(T x, size_t k) -> size_t;
  template<unsigned_integer T> constexpr auto bit_select_zero(T x, size_t k) -> size_t;
  template<unsigned_integer T> constexpr auto bit_rank_one(T x, size_t i) -> size_t;
  template<unsigned_integer T> constexpr auto bit_rank_zero(T x, size_t i) -> size_t;

  // the power of two
  template<block_range R> constexpr auto has_single_bit(R const& blocks) noexcept(see below) -> bool;

  // writing to an output range
  template<block_range R, block-output-range<R> Out> constexpr auto bit_floor(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out> constexpr auto bit_ceil(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out> constexpr auto bit_reset_lowest_one(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out> constexpr auto bit_isolate_lowest_one(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out> constexpr auto bit_reverse(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out> constexpr auto byteswap(R const& blocks, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out>
    constexpr auto bit_repeat(R const& blocks, size_t l, Out&& out) -> void;
  template<block_range R, block_range M, block-output-range<R> Out>
    constexpr auto bit_compress(R const& src, M const& mask, Out&& out) -> void;
  template<block_range R, block_range M, block-output-range<R> Out>
    constexpr auto bit_expand(R const& src, M const& mask, Out&& out) -> void;
  template<block_range R, integer S, block-output-range<R> Out>
    constexpr auto shl(R const& blocks, S s, Out&& out) -> void;
  template<block_range R, integer S, block-output-range<R> Out>
    constexpr auto shr(R const& blocks, S s, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out>
    constexpr auto rotl(R const& blocks, ptrdiff_t s, Out&& out) -> void;
  template<block_range R, block-output-range<R> Out>
    constexpr auto rotr(R const& blocks, ptrdiff_t s, Out&& out) -> void;
}
```

A range of blocks is read as one wide unsigned integer: block 0 is the least significant, and within a block bit 0 is.
Each overload answers what its word form answers for that integer. Nothing here knows whether the bits are a set, a
sequence or a string.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `blocks`, `src`, `mask` | the blocks read |
| `k` | the rank of the one or the zero to find, counting from zero |
| `l` | the number of low bits repeated |
| `s` | the count of a shift or a rotation |
| `out` | where the result is written |

*Constraints:*

- `R` and `M` model [`block_range`](../concepts/block_range.md). A C array, a `std::array`, a `std::vector` and a
  `std::span` of `uint64_t` are ranges of blocks. A `std::vector<bool>`, a `std::deque`, an array of a signed type, a
  `std::string` and a `std::span` of `volatile` blocks are not.
- *`block-output-range<R>`*: `Out` models `ranges::contiguous_range` and `ranges::sized_range`, its reference type is
  an lvalue reference to `R`'s value type, and it is an lvalue or models `ranges::borrowed_range`.
- For `bit_compress` and `bit_expand`, `R` and `M` have the same value type.
- `S` models `integer`.

*Preconditions:*

- An overload that writes takes ranges of one size: `out`, `blocks` and, where there is one, `mask`.
- `out` is one of the ranges read, block for block, or overlaps none of them.
- `bit_ceil`: the result is representable in the range, so the range is not empty.
- `bit_repeat`: `l > 0`.

### Effects and return values

Let `B` be the number of bits of the range, its size times the width of a block, and `x` the integer it is read as.

- The counts, `bit_width` and `has_single_bit` return what their word forms return for `x` at a width of `B`. An
  empty range has no bits: its counts and width are zero, and it has no single bit.
- The word overloads in `xstd::ranges` return what the `int` forms in `xstd` return for `x`, as a `size_t`, and
  the selects and the ranks on a word have the `int` forms' precondition on `k` and `i`.
- `bit_select_one` and `bit_select_zero` return a [`bit_select_result`](bit_select_result.md). Where `x` has a one, or
  a zero, of rank `k`, `position` is its position and `missing` is zero. Otherwise `position` is `B` and `missing` is
  how many more the range would have needed, at least one.
- `bit_rank_one` and `bit_rank_zero` return the ones, or the zeros, of `x` below position `i`, for `i <= B`, as their
  word forms do at a width of `B`.
- The others write to `out` what their word form returns for `x` at a width of `B`:
    - `shl` and `shr` move towards the high and the low end, zeros entering, a negative count moving the other way, and
      a count of `B` or more in magnitude leaving zero;
    - `rotl` and `rotr` reduce `s` modulo `B`, a negative count turning the other way, and do nothing to an empty range;
    - `bit_repeat` with `l >= B` copies the range.

### Exceptions

- The counts, `bit_width` and `has_single_bit` have the exception specification `nothrow_const_operators<T>`, for the
  block type `T`, and the word overloads of the counts and `bit_width` for the word's type `T`.
- The selects, the ranks and every overload that writes are not `noexcept`: they have preconditions.
- *Throws:* Nothing, for a block type whose operators throw nothing.

### Remarks

- Counts and positions are `size_t`, where the `int` forms in `xstd` follow `<bit>`: a range can hold more bits than
  an `int` counts. No overload in `xstd` takes a range: `xstd::popcount(blocks)` and `xstd::rotl(blocks, s, out)` do
  not compile, as `std::popcount(blocks)` does not.
- `out` may be an input, so each overload is its own in-place form. `bit_compress` and `bit_expand` take `out` as
  either the source or the mask.
- Left is towards the high bit of the last block, as a word's left is towards its high bit.
- `bit_select_one` and `bit_select_zero` have no precondition on `k`, where the word forms have one: a caller walking
  several ranges carries on into the next with `k = missing - 1`.
- Each is a constant expression for a block type whose operations are.

### Notes

- A range is whole blocks. A caller with a window of bits masks its first and last block, calls the word form on
  each, and calls the range overload on the blocks between.
- The word overloads are constrained on an integer type and these on a range, so a call is never ambiguous.
- A caller walking blocks by a `size_t` index calls the word overloads in `xstd::ranges` on each block and sums
  their counts with no cast.

### Example

```cpp
--8<-- "examples/bit/block_ranges.cpp"
```

Output:

```text
--8<-- "examples/bit/block_ranges.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`block_range`](../concepts/block_range.md) | what the overloads take |
| [`bit_select_result`](bit_select_result.md) | what the selects return |
| [`bit_select_one`](bit_select_one.md), [`bit_select_zero`](bit_select_zero.md) | the word forms, with their precondition |
| [`bit_rank_one`](bit_rank_one.md), [`bit_rank_zero`](bit_rank_zero.md) | the word forms, with their precondition |
| [`<xstd/ints/bit.hpp>`](index.md) | the word forms of all of them, and every header here |
