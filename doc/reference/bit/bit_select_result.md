# `<xstd/ints/bit/bit_select_result.hpp>`

## `xstd::bit_select_result`

```cpp
struct bit_select_result {
  size_t position;
  size_t missing;

  friend auto operator==(bit_select_result const&, bit_select_result const&) -> bool = default;
};
```

What [`bit_select_one` and `bit_select_zero`](block_ranges.md) return for a range of blocks: where the selection
stopped.

### Members

| Member | Meaning |
| :----- | :------ |
| `position` | the position of the bit found, or the range's number of bits where it holds too few |
| `missing` | zero where the bit was found, and otherwise how many more the range would have needed |

### Remarks

- It is an aggregate of two `size_t`, trivially copyable, and binds as `auto [position, missing]`.
- A result with `missing == 0` names a bit of the range. One with `missing > 0` has `position` equal to the range's
  number of bits, and the rank to carry into a following range is `missing - 1`.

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
| [Ranges of blocks](block_ranges.md) | the overloads that return it |
