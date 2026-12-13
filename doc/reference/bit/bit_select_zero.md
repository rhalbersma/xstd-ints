# `<xstd/ints/bit/bit_select_zero.hpp>`

## `xstd::bit_select_zero`

```cpp
template<unsigned_integer T>
  constexpr auto bit_select_zero(T x, int k) -> int;
```

The position of the zero of rank `k` in an unsigned integer. An xstd extension beside
[`bit_select_one`](bit_select_one.md), as `countr_one` stands beside `countr_zero`: no paper proposes it, and it has no
`<bit>` counterpart to forward to.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | the value whose zeros are searched |
| `k` | the rank of the zero to find, counting from zero |

*Constraints:* `T` models `unsigned_integer`. `bool`, the character types, a signed type and a signed bit-precise type
are turned away.

*Preconditions:* `0 <= k` and `k < N - popcount(x)`.

### Return value

*Returns:* The `n` in `[0, N)` for which `x[n]` is zero and exactly `k` of `x[0]`, …, `x[n-1]` are zero: the position
of `x`'s zero of rank `k`, counting from zero at the least significant end.

### Exceptions

- *Throws:* Nothing, for a `T` whose operators throw nothing.
- It is not `noexcept`, for any type.

### Remarks

- A call that violates the precondition is not a core constant expression, whether or not `NDEBUG` is defined.
- The rank and the result are `int`, as the counting functions' results are, whatever the width of `T`.
- It answers for a `T` narrower than `int`, where `bit_select_one(~x, k)` does not compile: integral promotion makes
  `~x` an `int`, which `unsigned_integer` turns away.
- A type no wider than a block calls the block kernel once. A wider type skips whole blocks by their zeros,
  subtracting them from `k`, until the zero of rank `k` lies in the current block, and adds that block's offset to what
  the block kernel finds there. The padding above the width of the last block is never reached, since the precondition
  puts the zero below it.
- The block kernel is `bit_select_one`'s over the block's complement: one `PDEP` of `2^k` through `~x` and the deposit's
  `countr_zero` where `XSTD_INTS_HAS_FAST_BMI2` is defined, and Vigna's broadword select of `~x` everywhere else and in
  every constant expression.

### Notes

- It is `bit_select_one` of the complement: `bit_select_zero(x, k) == bit_select_one(static_cast<T>(~x), k)`.
- It is the inverse of the rank of zeros: exactly `k` zeros of `x` lie below the zero it finds. At rank zero it is
  `countr_one(x)`.
- Every rank of zero is its own position, and the zeros on either side of bit 64 are found in order.
- A call is a constant expression for every type it takes.

### Example

```cpp
--8<-- "examples/bit/bit_select_zero.cpp"
```

Output:

```text
--8<-- "examples/bit/bit_select_zero.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`bit_select_one`](bit_select_one.md) | the position of the one of a given rank |
| [`ranges::bit_select_zero`](block_ranges.md) | the same selection with a `size_t` rank and position, over a word or a range of blocks |
| [`countr_one`, `popcount`](countl_zero.md) | its answer at rank zero, and what bounds `k` |
| [Notation](shl.md#notation-for-the-bit-permutations) | what `N`, `x[n]` and a block mean here |
