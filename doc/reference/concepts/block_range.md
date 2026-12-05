# `<xstd/ints/concepts/block_range.hpp>`

## `xstd::block_range`

```cpp
template<class R>
concept block_range =
  ranges::contiguous_range<R> and ranges::sized_range<R> and
  unsigned_integer<ranges::range_value_t<R>> and
  (not is_volatile_v<remove_reference_t<ranges::range_reference_t<R>>>);
```

What the [overloads over a range of blocks](../bit/block_ranges.md) take: unsigned integers in contiguous storage of
known size, read as one wide unsigned integer with block 0 least significant. An xstd extension: the standard's `<bit>`
takes one integer.

### Models

- A C array, a `std::array`, a `std::vector` and a `std::span` of any unsigned exact-width type model it, with mutable
  or `const` blocks, and so does a range of `uint128` where the platform has it.
- `std::vector<bool>` and `std::bitset<N>` do not, as they pack their own bits; nor does `std::deque`, which keeps its
  blocks in pieces.
- A range of a signed type, of `std::byte` or of `char` does not: its value type is no `unsigned_integer`.
- A `std::span` of `volatile` blocks does not. Its every access is observable, as for a device register, where the
  overloads read each block once and merge what they read.

### Notes

- It asks nothing of the range's iterator beyond contiguity, and takes no subscript: the overloads read through
  `ranges::data` and `ranges::size`.
- A range of `const` blocks is one, but cannot be written to: the overloads that write take a second, mutable range.

### Example

```cpp
--8<-- "examples/concepts/block_range.cpp"
```

Output:

```text
--8<-- "examples/concepts/block_range.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [Ranges of blocks](../bit/block_ranges.md) | the overloads constrained on it |
| [`unsigned_integer`](unsigned_integer.md) | what each block is |
| [`std::ranges::contiguous_range`](https://en.cppreference.com/w/cpp/ranges/contiguous_range) | the storage it asks for |
