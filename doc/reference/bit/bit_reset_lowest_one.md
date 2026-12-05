# `<xstd/ints/bit/bit_reset_lowest_one.hpp>`

## `xstd::bit_reset_lowest_one`

```cpp
template<unsigned_integer T>
  constexpr auto bit_reset_lowest_one(T x) noexcept(nothrow_const_operators<T>) -> T;
template<block_range R, block-output-range<R> Out>
  constexpr auto bit_reset_lowest_one(R const& blocks, Out&& out) -> void;
```

An unsigned integer with its lowest one cleared. An xstd extension: no paper proposes it, and it has no `<bit>` counterpart to forward to.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | the value whose lowest one is taken |
| `blocks` | a [range of blocks](block_ranges.md), read as one wide integer |
| `out` | where the result is written, as many blocks as `blocks`, which may be `blocks` itself |

*Constraints:* `T` models `unsigned_integer`. `bool`, the character types, a signed type and a signed bit-precise type
are turned away.

### Return value

*Returns:* `x` with its lowest one cleared: `x & (x - 1)`, and zero for zero.

The range overload writes to `out` what the word form returns for the wide value. The lowest one of `x` is cleared: in the first block that has a one, and every other block is copied.

### Exceptions

- The word form has the exception specification `nothrow_const_operators<T>`.
- The range overload is not `noexcept`: `out` must be as long as `blocks`, and either be it or lie apart from it.

### Remarks

- It has a wide contract: every value is in its domain, zero included.
- It casts back after each operation, so a type narrower than
  `int` is not left in its promoted form.
- Under `-mbmi`, GCC 15 and Clang 22 compile a 64-bit call to the one instruction `BLSR`.

### Notes

- The highest-bit counterpart is `x ^ bit_floor(x)`, which clears the highest one and needs no function of its own.

### Example

```cpp
--8<-- "examples/bit/bit_reset_lowest_one.cpp"
```

Output:

```text
--8<-- "examples/bit/bit_reset_lowest_one.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`bit_isolate_lowest_one`](bit_isolate_lowest_one.md) | the lowest one on its own, which this clears |
| [`countr_zero`](countl_zero.md) | the position of the lowest one |
| [`bit_floor`](has_single_bit.md) | the highest one on its own; `x ^ bit_floor(x)` clears it |
| [Ranges of blocks](block_ranges.md) | what the range overload reads and writes |
