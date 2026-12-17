# `<xstd/ints/cstdlib/abs.hpp>`

## `xstd::abs`

```cpp
template<integer I>
    requires (not is_unsigned_v<promoted_t<I>>)
  constexpr auto abs(I x) noexcept(nothrow_const_operators<I>) -> promoted_t<I>;
```

The magnitude of an integer, in the type `std::abs` gives: its promoted type, `int` for a type narrower than `int`.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | an integer value |

*Constraints:* `I` models `integer`, and `promoted_t<I>` is not unsigned: an unsigned type takes part only where
[[conv.prom]](https://eel.is/c++draft/conv.prom) promotes it to `int`, as
[[c.math.abs]/2](https://eel.is/c++draft/c.math.abs#2) has it since [LWG 2192](https://wg21.link/lwg2192).
`abs(0u)` is ill-formed; [`uabs`](uabs.md) is what such a call means.

*Preconditions:* `x != xstd::numeric_limits<promoted_t<I>>::min()`, whose negation
`promoted_t<I>` cannot hold. Below `int` no value violates it: `abs` of `int8_t`'s minimum is `128`.

### Return value

*Returns:* `x` converted to `promoted_t<I>` if it is not negative, and the negation of that otherwise.

### Exceptions

The exception specification is `nothrow_const_operators<I>`.

### Remarks

It generalizes `abs`, `labs`, `llabs` and `imaxabs` ([[c.math.abs]](https://eel.is/c++draft/c.math.abs), `constexpr`
since [P0533R9](https://github.com/cplusplus/papers/issues/104)) to every `integer`, `xstd::int128` among them, and
returns the type they return for every type they take: `int` for an `int8_t`, `short` or `unsigned char`, and the type
itself for `int` and wider, `xstd::int128` and `bit_int<N>`, which
[[conv.prom]](https://eel.is/c++draft/conv.prom) leaves as they are.

### Notes

- A call is a constant expression.
- An enumeration is not an `integer` and is turned away, where `std::abs` takes an unscoped one through its promotion.
  Write `abs(+e)` for an unscoped enumeration, or `abs(std::to_underlying(e))` for either kind.
- Only the magnitude promotes: [`div`](div.md) and its siblings return `div_result<I>` at the operands' own width.

### Example

```cpp
--8<-- "examples/cstdlib/abs.cpp"
```

Output:

```text
--8<-- "examples/cstdlib/abs.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`uabs`](uabs.md) | the magnitude as the unsigned counterpart of `promoted_t<I>`, total over `min()` |
| [`promoted_t`](../type_traits/promoted.md) | the type it returns |
| [`sign`](sign.md) | the sign the magnitude leaves out |
| [`std::abs`](https://en.cppreference.com/w/cpp/numeric/math/abs) | the standard functions it generalizes |
