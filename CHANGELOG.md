# Changelog

Each release of xstd-ints, newest first. A version is a tag `vX.Y.Z` matching `project(VERSION)` in
[CMakeLists.txt](CMakeLists.txt); an entry is written from the pull requests merged since the previous tag, grouped
by what a user of the library meets. The numbers are this repository's pull requests; what predates the first, #239, which split the repository out of
earlier work, carries none.

## 0.6.1 (2026-12-27)

### `<bit>`

- `xstd::ranges::shl` and `shr` no longer draw VS 2022's C4127 at `/W4`, a warning about a constant condition, from
  the project that calls them.

### How it is checked

- CI runs cpp-ci v0.27.1, which leaves out a test whose every input is what it was when the test last passed. The
  weekly run on `main` still builds and runs them all.

## 0.6.0 (2026-12-25)

### `<bit>`

- `xstd::ranges::shl`, `shr`, `rotl` and `rotr` over more than eight blocks run on standard algorithms, which GCC and
  Clang vectorize, except at the lengths and counts up to sixteen blocks where a plain loop is faster.
  A range whose length only the run time knows pays a test of that length, a fraction of a nanosecond at a few blocks.
- `xstd::ranges::shl` and `shr` over one or two blocks whose number the range's type fixes shift them as straight-line
  code, with no branch on the count.
- `xstd::ranges::bit_reverse` and `byteswap` in place over eight or more blocks trade four blocks from each end at a
  time, which Clang vectorizes.
- `xstd::ranges::countl_zero`, `countl_one`, `countr_zero` and `countr_one` pass over sixteen blocks at a time, which
  GCC and Clang vectorize.

### How it is checked

- The tests take Boost.Int128 as Boost 1.93.0 ships it.
- CMake 4.2 is the oldest version that builds it, in place of 3.28.
- CI runs cpp-ci v0.26.0, whose GCC legs run in a Debian testing container, here as in CI.

## 0.5.3 (2026-12-21)

The library is unchanged.

### How it is checked

- CMake 3.28 is the oldest version that builds it, as in every sibling library, in place of 3.30 (#430).
- Every standard library suite runs at the trunk commit the development rung builds with (#430).

## 0.5.2 (2026-12-21)

The library is unchanged: only the contributors' notes on the CI queue are new (#429).

## 0.5.1 (2026-12-18)

### `<cstdlib>`

- `uabs` returns an unsigned argument as it is, `unsigned short` included, and takes two statements on a signed one,
  so a Debug build's `div`, which asserts through it, evaluates in as few constant-evaluation steps as with
  `unsigned_abs`. 0.5.0 sent an unsigned type that promotes to `int` through the signed path, which put libc++'s
  `vector<bool>` test of `copy` over clang's default limit against xstd-bits' bit vector (#428).

## 0.5.0 (2026-12-18)

### `<cstdlib>`

- `unsigned_abs` is `uabs`, in `<xstd/ints/cstdlib/uabs.hpp>`, after C2y's `uabs` and the `std::uabs`
  that P4247 proposes. It returns the unsigned counterpart of the type `abs` returns, so a type narrower than `int` is
  promoted first: `uabs(short{-5})` is an `unsigned int`, where `unsigned_abs` gave an `unsigned short`. It still takes
  the unsigned types, which P4247 refuses (#426).

## 0.4.0 (2026-12-16)

### `<bit>`

- **Breaking:** every overload over a range of blocks is in `xstd::ranges` and in a header of its own under
  `<xstd/ints/bit/ranges/>`, as `ranges::rotl` is in `<xstd/ints/bit/ranges/rotl.hpp>`. The writers and
  `has_single_bit` join the counts there: `xstd::rotl(blocks, s, out)` becomes `xstd::ranges::rotl(blocks, s, out)`.
  `<xstd/ints/bit/ranges.hpp>` exports every range form, and `<xstd/ints/bit.hpp>` exports it beside the integer
  forms (#423).
- A header under `<xstd/ints/bit/>` declares the integer forms alone, so `<xstd/ints/bit/popcount.hpp>` preprocesses
  to about 11 thousand lines rather than 70 thousand, and none of them includes `<functional>` (#423).

### How it is checked

- CI runs on rhalbersma/cpp-ci v0.22.0, whose layering check classifies `bit/ranges` as a folder nested in `bit`
  (#423).

## 0.3.0 (2026-12-16)

### `<bit>`

- **Breaking:** `countl_zero`, `countl_one`, `countr_zero`, `countr_one`, `popcount` and `bit_width` return `int`, as
  `<bit>`'s do, for every unsigned integer, and return the standard function's result unconverted where they forward
  to it. `bit_select_one` and `bit_select_zero` take their rank and return their position as `int`, and a negative
  rank violates their precondition. `bit_rank_one` and `bit_rank_zero` take their position and return their count as
  `int`, and a negative position violates their precondition.
- **Breaking:** the overloads of those ten over a range of blocks are in `xstd::ranges`, where they keep their
  `std::size_t` counts, ranks and positions; `xstd::popcount(blocks)` and `xstd::bit_rank_one(blocks, i)` do not
  compile. `xstd::ranges` also takes a single unsigned integer, read as a range of one block, and answers it in
  `std::size_t` (#416).
- `bit_compress` and `bit_expand` forward to libstdc++'s, which lowers them to PEXT and PDEP wherever BMI2 is
  enabled, except on a target where both are microcoded, such as znver2, which keeps xstd's own kernels (#415).

### How it is checked

- Android and iOS run, and the canary runs weekly (#411). The documentation's examples print with `std::print`
  rather than iostreams (#419).
- CI runs on rhalbersma/cpp-ci v0.21.2 (#421).

## 0.2.4 (2026-12-11)

The headers are unchanged from 0.2.3.

- The vcpkg overlay port, the Conan recipe and their Packaging workflow are gone: the library is fetched by its tag
  and goes to no package registry (#409).
- The nightly canary reports how its dispatched runs ended, in one issue labelled `canary` kept open while any of them
  fails (#410).
- CI runs on rhalbersma/cpp-ci v0.18.0 (#410).

## 0.2.3 (2026-12-09)

The headers are unchanged from 0.2.2.

- CI runs on rhalbersma/cpp-ci v0.17.0 (#403).

## 0.2.2 (2026-12-05)

### `<bit>`

- `bit_rank_one` and `bit_rank_zero`, the ones or the zeros of an unsigned integer below a position, in
  `<xstd/ints/bit/bit_rank_one.hpp>` and `<xstd/ints/bit/bit_rank_zero.hpp>`: the inverses of `bit_select_one` and
  `bit_select_zero`. They take the position as a `std::size_t` up to the width, where the masked `popcount` they
  replace shifts by the width, and each has an overload over a range of blocks (#406).
- `bit_reset_lowest_one` and `bit_isolate_lowest_one`, an unsigned integer without its lowest one and its lowest one on
  its own, in `<xstd/ints/bit/bit_reset_lowest_one.hpp>` and `<xstd/ints/bit/bit_isolate_lowest_one.hpp>`: `x & (x - 1)`
  and `x & -x`, total, with the casts a type narrower than `int` needs, and each has an overload over a range of blocks
  that writes to an output range, which may be the input (#406).

## 0.2.1 (2026-12-05)

### Concepts

- `block_range`, what the overloads over a range of blocks take, is public in `<xstd/ints/concepts/block_range.hpp>`,
  so a library building on those overloads can constrain its own functions the same way (#404).
- A range of `volatile` blocks is not one, and the overloads turn it away at overload resolution rather than fail to
  compile inside: they read each block once and merge what they read, where `volatile` asks for every access (#404).

### `<bit>`

- The range overloads of `<xstd/ints/bit.hpp>` compile on GCC 17's checking builds, such as its trunk snapshots,
  which stopped on an internal compiler error in the first header to name the block type of two ranges, as
  `bit_compress` and `bit_expand` do (#405).

## 0.2.0 (2026-11-29)

### `<bit>`

- **Breaking:** the counting functions return `std::size_t`, where `<bit>`'s return `int`: `countl_zero`,
  `countl_one`, `countr_zero`, `countr_one`, `popcount` and `bit_width`. A count is then the type an index into a
  range of blocks already has. Code that keeps a result in an `int` converts it (#399).
- **Breaking:** `bit_select` is `bit_select_one`, and takes its rank and returns its position as `std::size_t` (#399).
- `bit_select_zero`, the position of the k-th zero bit, beside it as `countr_one` stands beside `countr_zero`. It
  answers for the types narrower than `int`, whose complement `bit_select_one` cannot take (#399).
- Every function of `<xstd/ints/bit.hpp>` has an overload over a range of blocks: a contiguous range of unsigned
  integers, such as a `std::array`, a `std::vector` or a `std::span` of `uint64_t`, read as one wide integer with block
  0 least significant. The counts, `bit_width` and `has_single_bit` return their answer. `bit_select_one` and
  `bit_select_zero` return a `bit_select_result`, the position and how many the range was short. The rest write to an
  output range, which may be the input: `bit_floor`, `bit_ceil`, `bit_reverse`, `bit_repeat`, `bit_compress`,
  `bit_expand`, `byteswap`, `shl`, `shr`, `rotl` and `rotr` (#400).

## 0.1.0 (2026-11-07)

The first release: integer extensions to the C++ standard library, open to the 128-bit integer classes and to
bit-precise integers where the standard is closed over the built-in types. It needs a C++23 compiler, and CMake 3.30
or later for the supplied CMake project.

### `<bit>`

- The C++20 and C++23 functions, `has_single_bit`, `bit_ceil`, `bit_floor`, `bit_width`, `rotl`, `rotr`,
  `countl_zero`, `countl_one`, `countr_zero`, `countr_one`, `popcount` and `byteswap`, for every xstd integer: the
  standard integer types, `int128` and `uint128`, `unsigned _BitInt(N)` and the 128-bit types of Boost.Int128 and
  Abseil (#271, #278).
- C++29's bit permutations from P3104R6, `bit_reverse`, `bit_repeat`, `bit_compress` and `bit_expand` (#275), and its
  shifts from P3793R2, `shl` and `shr`, for every pair of xstd integers (#279).
- `bit_select`, the position of the k-th one bit, which has no standard counterpart (#289).
- Each function forwards to `std::` where the standard library declares the call for the type, and runs its own
  kernel otherwise: `PEXT` and `PDEP` where BMI2 is fast, `RBIT` on AArch64, GFNI on x86-64, and portable `constexpr`
  kernels everywhere else (#280, #300, #336).

### Integers, limits and traits

- `int128` and `uint128`, wherever the target has a 128-bit integer and absent elsewhere (#284), and `bit_int<N>` and
  `bit_uint<N>` for bit-precise integers, with `XSTD_HAS_INT128` and `XSTD_HAS_BIT_INT` to test for them.
- `numeric_limits`, `is_signed`, `is_unsigned`, `make_signed`, `make_unsigned` and `promoted_t`, answering for the
  128-bit classes and bit-precise integers as the standard's answer for the built-in types.
- The concepts `integer`, `signed_integer`, `unsigned_integer` and `integer_class`, which admit paired integer-class
  types where `std::integral` does not and ask an integer-class type for a width (#376), `nothrow_const_operators`,
  `bit_mask` for the standard's bitmask types (#270) and `alignable`.

### Division, `abs` and `to_chars`

- `div`, `div_floor`, `div_ceil` and `div_euclid`, each returning a `div_result` at the operands' own width (#274),
  with `sign` and `unsigned_abs`.
- `abs`, returning the promoted type as `std::abs` does for the built-in types (#370), and ill-formed, as LWG 2192 makes
  `std::abs`, for an unsigned type that promotes to no `int`.
- `to_chars` for every xstd integer, forwarding where `std::to_chars` takes the type (#339), and a `std::formatter`
  for `div_result` with the tuple's format specifications (#269, #333).
- `align_up`, `align_down` and `is_aligned`.

### Other libraries

- `<xstd/ints/ext/boost/int128.hpp>` and `<xstd/ints/ext/absl/int128.hpp>` make Boost.Int128's and Abseil's 128-bit
  types xstd integers, held to the integer concepts by tests over both (#333).
- `<xstd/ints/ext/boost/hash2.hpp>` hashes every xstd integer through Boost.Hash2 with `hash_append_int` (#273).
- A vcpkg overlay port and a Conan 2 recipe in the repository, tested from a clean project on Linux, macOS and Windows;
  neither goes to its registry before v1.0.0 (#373).

### Platforms

GCC 15, 16 and trunk; Clang 22, 23 and trunk, with libstdc++ and with libc++; Apple Clang from Xcode 16.4 and 26.6;
MSVC and clang-cl on Visual Studio 2022, 2026 and 2026 Preview, x64 and x86; MinGW; Emscripten for wasm32; i686; and
s390x, big-endian, under QEMU (#284, #291, #295, #363). The README's matrix gives the exact versions.

### How it is checked

- Every precondition the library asserts is held by a death test (#365), and line and branch coverage stays at 100%.
- Every 16-bit pair is swept through the bit permutations and the divisions (#310), and the portable kernels are
  checked against implementations xstd did not write, SIMDe, sux and Boost.Multiprecision, up to 1024 bits (#371).
- The portable kernels are proved equal to their specifications with Z3 (#323), checked for secret-dependent branches
  and addresses under memcheck (#338), fuzzed (#285, #332) and scored by the mutants Mull plants (#324).
- libc++'s, libstdc++'s and the MSVC STL's own tests of what xstd mirrors run against xstd (#368, #370, #383, #385).
- The instructions the bit kernels compile to are checked on x86-64 and AArch64 (#308), and the kernels are
  benchmarked (#325) and run in a chess move generator against the published perft counts (#342).
- Every public header is a leaf over its definition, so deleting one breaks no other (#386), and every reference page
  shows a compiled example whose output is checked on every platform (#389).
