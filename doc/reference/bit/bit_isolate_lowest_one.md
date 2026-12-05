# `<xstd/ints/bit/bit_isolate_lowest_one.hpp>`

## `xstd::bit_isolate_lowest_one`

```cpp
template<unsigned_integer T>
  constexpr auto bit_isolate_lowest_one(T x) noexcept(nothrow_const_operators<T>) -> T;
template<block_range R, block-output-range<R> Out>
  constexpr auto bit_isolate_lowest_one(R const& blocks, Out&& out) -> void;
```

The lowest one of an unsigned integer on its own. An xstd extension: no paper proposes it, and it has no `<bit>` counterpart to forward to.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | the value whose lowest one is taken |
| `blocks` | a [range of blocks](block_ranges.md), read as one wide integer |
| `out` | where the result is written, as many blocks as `blocks`, which may be `blocks` itself |

*Constraints:* `T` models `unsigned_integer`. `bool`, the character types, a signed type and a signed bit-precise type
are turned away.

### Return value

*Returns:* The lowest one of `x` on its own: `x & -x`, and zero for zero.

The range overload writes to `out` what the word form returns for the wide value. Every block is cleared but the first that has a one, which keeps only its lowest one.

### Exceptions

- The word form has the exception specification `nothrow_const_operators<T>`.
- The range overload is not `noexcept`: `out` must be as long as `blocks`, and either be it or lie apart from it.

### Remarks

- It has a wide contract: every value is in its domain, zero included.
- It is written without a unary minus on an unsigned type, and casts back after each operation, so a type narrower than
  `int` is not left in its promoted form.
- Under `-mbmi`, GCC 15 and Clang 22 compile a 64-bit call to the one instruction `BLSI`.

### Notes

- The highest-bit counterpart is `bit_floor(x)`, which isolates the highest one and needs no function of its own.

### Example

```cpp
--8<-- "examples/bit/bit_isolate_lowest_one.cpp"
```

Output:

```text
--8<-- "examples/bit/bit_isolate_lowest_one.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`bit_reset_lowest_one`](bit_reset_lowest_one.md) | the rest of the value, without the one this keeps |
| [`countr_zero`](countl_zero.md) | the position of the lowest one |
| [`bit_floor`](has_single_bit.md) | the highest one on its own, this function's highest-bit counterpart |
| [Ranges of blocks](block_ranges.md) | what the range overload reads and writes |
