# `<xstd/ints/cstdlib/uabs.hpp>`

## `xstd::uabs`

```cpp
template<integer I>
  constexpr auto uabs(I x) noexcept(nothrow_const_operators<I>) -> xstd::make_unsigned_t<promoted_t<I>>;
```

The magnitude of an integer, as the unsigned counterpart of the type [`abs`](abs.md) returns. It is the `uabs` that
[P4247R0](https://wg21.link/p4247r0) proposes for `<cstdlib>`, after C2y's: `abs` without the undefined `min()`.

### Parameters

| Parameter | Meaning |
| :-------- | :------ |
| `x` | an integer value |

### Return value

*Returns:* The magnitude of `x` as `U`, which is `xstd::make_unsigned_t<promoted_t<I>>`: where `promoted_t<I>` is
signed, `U(0) - U(x)` if `x` is negative and `U(x)` otherwise; where it is unsigned, `x`.

### Exceptions

The exception specification is `nothrow_const_operators<I>`.

### Notes

- It is total: the magnitude of `min()` is `U(max()) + 1`, which no signed width holds and the unsigned counterpart
  does. A call is a constant expression.
- A type narrower than `int` is promoted first, as `abs` promotes it: `uabs(short{-5})` is an `unsigned int`, as
  [P4247R0](https://wg21.link/p4247r0)'s is. Bit-precise and integer-class types are not promoted.
- Over an unsigned type that does not promote to `int` the result type is `I` itself.
  [P4247R0](https://wg21.link/p4247r0) refuses the unsigned types; this `uabs` takes them, so that generic code asks
  the magnitude of any `integer` without a branch.
- An enumeration is not an `integer` and is turned away, where [P4247R0](https://wg21.link/p4247r0)'s non-template
  overloads take an unscoped one through its promotion. Write `uabs(+e)` for an unscoped enumeration, or
  `uabs(std::to_underlying(e))` for either kind.

### Example

```cpp
--8<-- "examples/cstdlib/uabs.cpp"
```

Output:

```text
--8<-- "examples/cstdlib/uabs.out"
```

### See also

| Entity | Relation |
| :----- | :------- |
| [`abs`](abs.md) | the magnitude as `promoted_t<I>`, with `min()` outside its domain from `int` up |
| [`promoted_t`](../type_traits/promoted.md) | the type the result is the unsigned counterpart of |
| [`make_unsigned`](../type_traits/make_unsigned.md) | names the result type |
| [`sign`](sign.md) | the sign the magnitude leaves out |
