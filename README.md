# Integer extensions to the C++ Standard Library

> "Go to the ant, thou sluggard; consider her ways, and be wise."
>
> Proverbs 6:6, King James Version

<!-- two epigraphs, not one -->

> "When in doubt, do as the ints do."
>
> Scott Meyers, Effective C++, 3rd edition, Item 18

[![Project Status: Active](https://www.repostatus.org/badges/latest/active.svg)](https://www.repostatus.org/#active)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/c%2B%2B-23-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/xstd-ints/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/xstd-ints)

xstd-ints is a small, portable, header-only collection of integer extensions to
the C++ standard library: concepts, traits, limits, division, alignment and
character conversion, open to integer-class types where the standard is closed
over the built-ins. It relies on the [C++23](https://wg21.link/N4950) standard
and targets the draft [C++29](https://wg21.link/std) standard library. All
public APIs are in namespace `xstd`.

## Do as the ints do

Abseil's `absl::int128` and Boost.Int128's `boost::int128::int128`, and their
unsigned halves, do as the ints do: they spell out every operator a built-in
integer has, specialize `std::numeric_limits` as integers, and compare with a
strong ordering. The standard library does not return the favour.
`std::integral` rests on `std::is_integral`, which a program may not specialize,
so no class type can satisfy it, and the standard's functions over integers,
such as those of `<bit>` and `<charconv>`, take only the built-in ones. The
standard does know class types that behave as integers, the integer-class types
of [[iterator.concept.winc]](https://eel.is/c++draft/iterator.concept.winc), but
admits only those an implementation supplies itself.

xstd's `integer_class` asks a type that subclause's questions rather than for
its name, so a type that does as the ints do qualifies, and so do the built-in
integers it imitates. Abseil's and Boost's 128-bit types qualify as they are.
`integer` asks one thing more, a signed and unsigned pair, named through xstd's
specializable `make_signed` and `make_unsigned`. Those two sign
transformations are all that `<xstd/ints/ext/absl/int128.hpp>` and
`<xstd/ints/ext/boost/int128.hpp>` adapt.

## Headers

The headers come at three levels:

- `<xstd/ints.hpp>` includes the whole library, the adaptors aside.
- An umbrella per standard header the library has counterparts for, named after it: `<xstd/ints/bit.hpp>` for
  `<bit>`, `<xstd/ints/cstdlib.hpp>` for `<cstdlib>`, and so on.
- Beneath each umbrella, in the folder of its name, a header per entity or per family of tightly related entities,
  such as `<xstd/ints/cstdlib/div.hpp>` or `<xstd/ints/cstdint/int128.hpp>` for the 128-bit pair.

The adaptors for third-party libraries sit apart, under `<xstd/ints/ext/>`. The umbrellas are:

<div class="headers" markdown>

| Header | Description |
| :----- | :---------- |
| `<xstd/ints/bit.hpp>` | The `<bit>` functions, widened to every unsigned integer with the 128-bit integer classes and `_BitInt` included, with C++29's bit permutations and shifts by any count. |
| `<xstd/ints/charconv.hpp>` | `std::to_chars`, widened to the integers it does not cover, and the buffer size that holds any value at any base. |
| `<xstd/ints/concepts.hpp>` | Open counterparts of `std::integral` and its signed and unsigned halves that admit integer-class types, with the bitmask, alignment and `noexcept`-operator concepts. |
| `<xstd/ints/cstdint.hpp>` | `bit_int<N>`, `bit_uint<N>`, `int128` and `uint128`: the platform's bit-precise and 128-bit integers, where it has them. |
| `<xstd/ints/cstdlib.hpp>` | `abs`, `unsigned_abs`, `sign`, and truncating, floored, ceiling and Euclidean division of any integer. |
| `<xstd/ints/format.hpp>` | A `std::formatter` that writes a division's quotient and remainder. |
| `<xstd/ints/limits.hpp>` | An open `std::numeric_limits`, specialized for the bit-precise integers. |
| `<xstd/ints/memory.hpp>` | Rounding a value up or down to a power-of-two alignment, and testing whether it is aligned. |
| `<xstd/ints/type_traits.hpp>` | Open sign traits and sign transformations, which users may specialize, and the type an integer's own operators yield. |
| `<xstd/ints/ext/absl.hpp>` | Pairs Abseil's `int128` and `uint128`, so that each models `integer`. |
| `<xstd/ints/ext/boost.hpp>` | Pairs Boost.Int128's 128-bit integers, and hashes any integer's value into a Boost.Hash2 algorithm. |

</div>

[The reference](doc/reference/index.md) lists each group's headers and specifies each entity, [the design notes](doc/design.md)
give the rationale and how to customize an integer-class type, and [the measurements](doc/measurements.md) the evidence. [CONTRIBUTING.md](CONTRIBUTING.md) builds the library itself.

## Usage

```cpp
#include <xstd/ints/cstdlib.hpp>
#include <xstd/ints/memory.hpp>
#include <climits>

static_assert(xstd::unsigned_abs(INT_MIN) == static_cast<unsigned>(INT_MAX) + 1u);
static_assert(xstd::align_up(100uz, 64) == 128);
static_assert(xstd::align_down(100uz, 64) == 64);
static_assert(not xstd::is_aligned(100uz, 64));

constexpr auto result = xstd::div_euclid(-8, 3);
static_assert(result.quotient == -3);
static_assert(result.remainder == 1);
```

If you lint with `clang-tidy` and use any Boost library, `misc-include-cleaner` reports that nothing provides the Boost
names you write: no Boost library ships the IWYU pragmas the check reads. The answer is one line in your own
`.clang-tidy`, which no library can supply for you:

```yaml
CheckOptions:
  misc-include-cleaner.IgnoreHeaders: 'boost/.*'
```

## Requirements

- A conforming [C++23](https://wg21.link/N4950) compiler
- CMake 3.30 or later when using the supplied CMake project
- No third-party runtime or library dependencies outside `<xstd/ints/ext/>`, each of whose headers needs the library
  it adapts, a target the consumer links itself

`<xstd/ints/format.hpp>` is the only header that depends on `<format>`. The front
door `<xstd/ints.hpp>` exports it along with everything else, so a translation unit
that wants no `<format>` names the domain umbrellas it uses instead: none of those
reaches it. The `<xstd/ints/ext/>` headers are the only ones that include a third-party
library, and no other header includes them: an adapted library is reached by naming
it.

CI covers the toolchains in the table below, and no older ones. The test suite has dependencies of its own, which
[CONTRIBUTING.md](CONTRIBUTING.md#test-suite-requirements) lists; none of them is needed to use the library.

## Installation

The library is header-only and its CMake target carries everything a consumer needs: the include directories and
`cxx_std_23`. Link `xstd::ints` and you are done: there is no `target_include_directories` or `CMAKE_CXX_STANDARD` to
set on your side.

All three methods below are built by the [Consumption workflow](.github/workflows/consumption.yml), on every pull
request, so what is written here is what is tested.

### `find_package`, against an installed copy

```cmake
find_package(xstd-ints 0.2.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE xstd::ints)
```

Installing needs no test dependencies:

```sh
cmake --preset no-tests   # or: cmake -S . -B build/no-tests -DBUILD_TESTING=OFF
cmake --install build/no-tests --prefix /where/you/want/it
```

The version file is written `SameMinorVersion`, so `find_package(xstd-ints 0.2.0)` accepts 0.2.x and rejects 0.3.0.

### `add_subdirectory`, against a vendored copy

```cmake
add_subdirectory(external/xstd-ints)
target_link_libraries(my_target PRIVATE xstd::ints)
```

`xstd::ints` is an alias of the real target, so it spells the same thing here as under `find_package`. The tests are
guarded by `PROJECT_IS_TOP_LEVEL` and do not configure when the library is a subdirectory, whatever your
`BUILD_TESTING` is set to.

### `FetchContent`, against the repository

```cmake
include(FetchContent)
FetchContent_Declare(
    xstd-ints
    GIT_REPOSITORY https://github.com/rhalbersma/xstd-ints.git
    GIT_TAG v0.2.4 # The newest release; main carries what has merged since.
)
FetchContent_MakeAvailable(xstd-ints)

target_link_libraries(my_target PRIVATE xstd::ints)
```

### The vcpkg manifest

[`vcpkg.json`](vcpkg.json) is this repository's own manifest, not a published port: it is what the `VCPKG_ROOT`-based
presets install from when you build **this** library. Its `test` feature, Boost.Align, Boost.Hash2 and Boost.Test, is
not a default feature, so a manifest-mode install resolves no Boost at all; the `*-vcpkg` presets name it through
`VCPKG_MANIFEST_FEATURES`. Consuming the library by any of the three methods above does not read this manifest at all.

## Continuous Integration

We continuously test the stable, qualification, and development branches of the
major [C++23](https://wg21.link/N4950) toolchains (compilers and standard
libraries) in both Debug and Release mode:

| Platform | Compiler   | Standard Library | Stable                    | Qualification             | Development                    | Status |
| :------- | :--------- | :--------------- | :------------------------ | :------------------------ | :----------------------------- | :----- |
| Linux    | GCC        | libstdc++        | 15                        | 16                        | 17-SVN                         | [![GCC](https://github.com/rhalbersma/xstd-ints/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/gcc.yml) |
| Windows  | MinGW      | libstdc++        | 15                        | 16                        | —                              | [![MinGW](https://github.com/rhalbersma/xstd-ints/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/mingw.yml) |
| Linux    | Clang      | libstdc++        | 22 (libstdc++ 15)         | 23 (libstdc++ 16)         | 24-SVN (libstdc++ 17-SVN)      | [![Clang](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang.yml) |
| Linux    | Clang      | libc++           | 22                        | 23                        | 24-SVN                         | [![Clang-libc++](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-libc%2B%2B.yml) |
| macOS    | Apple Clang | libc++          | 17.0.0 (Xcode 16.4)       | 21.0.0 (Xcode 26.6)       | —                              | [![Apple Clang](https://github.com/rhalbersma/xstd-ints/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/apple-clang.yml) |
| Windows  | Clang-CL   | MSVC             | 19.1.5 (VS 2022)          | 20.1.8 (VS 2026)          | 20.1.8 (VS 2026-Preview)       | [![Clang-CL](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-cl.yml) |
| Windows  | MSVC       | MSVC             | 2022 (17.11+)             | 2026                      | 2026-Preview                   | [![MSVC](https://github.com/rhalbersma/xstd-ints/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/msvc.yml) |
| Web      | Emscripten | libc++           | 6.0.12                    | —                         | —                              | [![Emscripten](https://github.com/rhalbersma/xstd-ints/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/emscripten.yml) |
| s390x    | GCC        | libstdc++        | 15                        | —                         | —                              | [![s390x](https://github.com/rhalbersma/xstd-ints/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/s390x.yml) |
| Android  | Clang      | libc++           | NDK r30: API 35, 36, 37   | —                         | —                              | [![Android](https://github.com/rhalbersma/xstd-ints/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/android.yml) |
| iOS      | Apple Clang | libc++          | Xcode 26.3, 26.6, 27: iOS 18, 26, 27 | —              | —                              | [![iOS](https://github.com/rhalbersma/xstd-ints/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/ios.yml) |

[CONTRIBUTING.md](CONTRIBUTING.md#the-ci-matrix) says what each channel is, and which legs run beyond the table.

Beyond the compilers, CI holds coverage at 100%, tests the tests by mutation, consumes the library through
`find_package`, `add_subdirectory` and `FetchContent`, runs the sanitizers, analyzes the code with Clang-Tidy, MSVC's `/analyze` and CodeQL, and builds the
documentation site:

[![Coverage](https://codecov.io/gh/rhalbersma/xstd-ints/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/xstd-ints)
[![Mutation](https://github.com/rhalbersma/xstd-ints/actions/workflows/mutation.yml/badge.svg)](doc/mutation.md)
[![Consumption](https://github.com/rhalbersma/xstd-ints/actions/workflows/consumption.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/consumption.yml)
[![Sanitizers](https://github.com/rhalbersma/xstd-ints/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/sanitizers.yml)
[![Clang-Tidy](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-tidy.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/clang-tidy.yml)
[![MSVC-Analyze](https://github.com/rhalbersma/xstd-ints/actions/workflows/msvc-analyze.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/msvc-analyze.yml)
[![CodeQL](https://github.com/rhalbersma/xstd-ints/actions/workflows/codeql.yml/badge.svg)](https://github.com/rhalbersma/xstd-ints/actions/workflows/codeql.yml)
[![Documentation](https://github.com/rhalbersma/xstd-ints/actions/workflows/pages.yml/badge.svg)](https://rhalbersma.github.io/xstd-ints/)

## License

<pre>
         Copyright Rein Halbersma 2014-2026.
Distributed under the <a href="http://www.boost.org/users/license.html">Boost Software License, Version 1.0</a>.
   (See accompanying file LICENSE_1_0.txt or copy at
         <a href="http://www.boost.org/LICENSE_1_0.txt">http://www.boost.org/LICENSE_1_0.txt</a>)
</pre>
