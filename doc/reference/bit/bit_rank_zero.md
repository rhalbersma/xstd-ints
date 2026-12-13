# `<xstd/ints/bit/bit_rank_zero.hpp>`

## `xstd::bit_rank_zero`

```cpp
template<unsigned_integer T>
  constexpr auto bit_rank_zero(T x, int i) -> int;
```

The number of zeros in an unsigned integer below a given position. An xstd extension beside
[`bit_select_zero`](bit_select_zero.md), which it inverts: no paper proposes it, and it has no `<bit>` counterpart to
forward to.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | the value whose zeros are counted |
| `i` | the position below which they are counted, the width included |

*Constraints:* `T` models `unsigned_integer`. `bool`, the character types, a signed type and a signed bit-precise type
are turned away.

*Preconditions:* `0 <= i` and `i <= N`.

### Return value

*Returns:* The number of `n` in `[0, i)` for which `x[n]` is zero.

### Exceptions

- *Throws:* Nothing, for a `T` whose operators throw nothing.
- It is not `noexcept`, for any type.

### Remarks

- A call that violates the precondition is not a core constant expression, whether or not `NDEBUG` is defined.
- The position and the result are `int`, as the counting functions' results are, whatever the width of `T`.
- It is total at `i == N`, where it counts every zero of `x`. The spelling it replaces,
  `popcount(x & ((T{1} << i) - 1))`, shifts by the width there, which is undefined.
- It is `i` less the ones below `i`, which takes no complement: the complement of a type narrower than `int` would
  count the promoted bits above it.

### Notes

- It is the inverse of select: below the zero of rank `k`, `bit_select_zero(x, k)`, it counts exactly `k`.
- `bit_rank_one(x, i) + bit_rank_zero(x, i)` is `i`.
- A call is a constant expression for every type it takes.

### Example

```cpp
--8<-- "examples/bit/bit_rank_zero.cpp"
```

Output:

```text
--8<-- "examples/bit/bit_rank_zero.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`bit_rank_one`](bit_rank_one.md) | the number of ones below a given position |
| [`bit_select_zero`](bit_select_zero.md) | the position of the zero of a given rank, which it inverts |
| [`countr_zero`, `popcount`](countl_zero.md) | its answer at the width |
| [Notation](shl.md#notation-for-the-bit-permutations) | what `N` and `x[n]` mean here |
| [`ranges::bit_rank_zero`](block_ranges.md) | the same count with a `size_t` position and result, over a word or a range of blocks |
