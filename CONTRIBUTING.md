# Contributing to xstd-ints

## Workflow

When adding or changing a public utility:

1. Add or update the relevant header under `include/xstd/`.
2. Add or update matching tests under `test/src/`, at the header's path; CMake creates one test executable per `.cpp`
   file in that directory. [Test suite requirements](#test-suite-requirements) has the layout.
3. Build and test locally (see below).
4. Update the feature table and examples in [README.md](README.md) when the public API changes. Each ```` ```cpp ```` block
   there is compiled as a test, so an example includes what it uses and declares what it names.
5. Give a new public entity its row in the relation table of [`doc/reference/index.md`](doc/reference/index.md), in the
   working draft's order, and a new header its reference page under `doc/reference/`, listed in `mkdocs.yml`'s `nav`.
6. Give a new header's reference page an `### Example` section before *See also*: a short program of typical use, at
   `examples/<group>/<header>.cpp`, and what it prints, at `<header>.out` beside it, which is written by running the
   example, never by hand. The page pulls both in with a `--8<--` line, so no code is copied into it. What it prints
   must be the same on every target, so it shows nothing that depends on the width of `long` or `wchar_t`, on
   endianness, or on `_BitInt` being available.

## What a PR must satisfy before it can merge

This repository enforces its quality bar through CI rather than through review discretion. A PR is mergeable once every required check below is green; none of these are aspirational:

- **Every compiler/platform leg passes.** See the table in [README.md](README.md) for the current matrix (GCC, MinGW, s390x, Clang, Clang libc++, Android, Emscripten, Apple Clang, iOS, Clang-CL, MSVC). Every leg a pull request runs is required, including every `Development` leg (`17-SVN`, `24-SVN`, `2026-Preview`), the `libc++` legs and the `Clang-CL` VS 2022 legs: xstd tracks the development channel deliberately and none of these are advisory. On a pull request each ladder builds only its floor and ceiling rungs, in Debug, while the single-purpose legs beside it run as they are; the weekly canary builds every rung and build type on `main`. [The CI matrix](#the-ci-matrix) says which legs run beyond the table, and which a pull request does not run.
- **`clang-tidy` is clean.** The [Clang-Tidy workflow](.github/workflows/clang-tidy.yml) runs the checks in [`.clang-tidy`](.clang-tidy) with `WarningsAsErrors: '*'` over the public headers, so any finding fails the job outright - there is no "advisory, fix later" mode.
- **MSVC's `/analyze` is clean.** The [MSVC-Analyze workflow](.github/workflows/msvc-analyze.yml) fills the same role on the MSVC side, on the three rungs the `msvc` ladder covers.
- **Line and branch coverage stay at 100%, project-wide and for the PR's own diff.** [`codecov.yml`](.github/codecov.yml) sets both the `project` and `patch` Codecov status checks to a 100% target with zero tolerance, backed by the [Coverage workflow](.github/workflows/coverage.yml)'s own `gcovr --fail-under-line 100 --fail-under-branch 100` gate. New code needs a test that exercises every line and branch it adds; existing coverage may not regress.

  Excluded from that bar, by the shared workflow: `assert(...)` contract checks, whose failure path is undefined behavior by design; compiler-synthesized `= default;` members, to which gcov cannot attribute a hit counter however often they run; the exception-unwinding branches gcov attaches to any call that could throw; and a line holding nothing but a closing brace, which carries no code of yours, only the unwind resume for a function with a local to destroy.

  **Code that cannot be tested does not get an exemption; it gets commented out.** If you cannot reach a line from a test, comment it out and say why, so that whoever uncomments it has to write the test. A `GCOVR_EXCL_LINE` marker has to sit on the line it excludes, above or below it does nothing, and `grep -rn GCOVR_EXCL include/` is the whole list of such concessions. Keep it short.

  Keep an `assert` on a line of its own, as the library does. The workflow drops assert branches by matching the start of a line, so an assert sharing a line with real code keeps a branch no test can take.

  Write a conditional across lines rather than packing it onto one. gcov counts per line, so a single-line `if`/`else` can only read as wholly covered or wholly uncovered, and a half-tested one reads as covered.
- **No sanitizer failures.** The [Sanitizers workflow](.github/workflows/sanitizers.yml) runs ASan+LSan, UBSan and the implicit-conversion sanitizer, against both libstdc++ and libc++. Leak detection is on.
- **The bit kernels compile to the instructions they exist for.** The [Codegen workflow](.github/workflows/codegen.yml) compiles [`test/codegen/`](test/codegen) to assembly with the stable rung's GCC and Clang, on an x86-64 and an AArch64 runner, and reads it with FileCheck - see [Codegen tests](#codegen-tests) below.
- **The standard library's own tests pass.** A `std_test_suites` leg of the GCC, Clang libc++ and MSVC ladders runs libstdc++'s, libc++'s and the MSVC STL's tests of the functions, traits, concepts and `numeric_limits` xstd mirrors against xstd's, each on its own library at the stable rung; the weekly [Test-suite trunk workflow](.github/workflows/std-test-suite-trunk.yml) runs GCC trunk's on its snapshot - see [Standard library test suites](#standard-library-test-suites) below.
- **The public headers stay self-sufficient.** Each header is compiled as its own translation unit (see `test/CMakeLists.txt`); don't rely on include order from another header.
- **A public header's compile cost does not grow unremarked.** The [Compile budget workflow](.github/workflows/compile-budget.yml) compiles each public header on its own under Clang, on a pull request that changes `include/`, and compares it with the base: it fails when a header's preprocessed lines, class template instantiations or function template instantiations grow by more than 5%, and reports the frontend's time beside them without gating on it. It is not a required check: growth the change earns is said so in the pull request, and the table in the job's summary shows which header grew and by how much.
- **The README's examples compile.** `test/CMakeLists.txt` writes each ```` ```cpp ```` block of [README.md](README.md) to a translation unit of its own, `readme.example<n>`, built with the tests' warnings on every leg. An example that includes an `<xstd/ints/ext/>` header is built where the library it adapts resolved, as that header's own test is, and one that names `xstd::int128` or `xstd::uint128` tests `XSTD_HAS_INT128` itself, as a test source does.
- **The reference's examples print what their pages show.** [`examples/CMakeLists.txt`](examples/CMakeLists.txt) builds each `examples/<group>/<header>.cpp` with the tests' warnings on every leg, and CTest runs it through [`examples/check_output.cmake`](examples/check_output.cmake), which compares what it prints with the `.out` beside it, line endings aside. An example of an `ext/` header builds where its library resolved, as the README's do. The site build fails on a header page without an Example section and on an example no page shows.
- **The documentation site builds.** The [Pages workflow](.github/workflows/pages.yml) runs `mkdocs build --strict` over the README and `doc/`, which fails on a link to a page or an anchor that does not exist, and deploys the site from `main`.
- **What no compiler checks holds.** The [Audit workflow](.github/workflows/audit.yml) runs cpp-ci's audit: every workflow stub is what [`.github/cpp-ci.toml`](.github/cpp-ci.toml) renders, and every other workflow is listed there as this repository's own; every name an include's trailing comment lists is one its file uses; and every `ranges::` says whose ranges it means. Edit the manifest, never a rendered stub, and render with `python3 -I "$(tools/cpp-ci.sh)/.github/actions/audit/stubs.py" --write`. `tools/ci-local.sh audit` runs the whole audit.
- **The headers stay layered.** The audit runs cpp-ci's layering check over the `#include` lines, against the folder kinds in [`tools/layering.toml`](tools/layering.toml). Every public header is a leaf that only the umbrellas and `ext/` include, a front over its definition in the shared `detail/`, so deleting one breaks nothing else. The shared `detail/` includes no public header, and a folder's own `detail/` serves that folder alone. A new folder is listed in `tools/layering.toml` before it lands.
- **`clang-format` is clean.** The [Clang-Format workflow](.github/workflows/clang-format.yml) runs `clang-format --dry-run --Werror` over every header, test source and example against [`.clang-format`](.clang-format), so any diff fails the job. Run `clang-format -i` on changed files before pushing, with **version 22 or newer**: before 22, clang-format reads `{ a * b }` in a requires-expression as a pointer declaration and rewrites the binary-operator rows of `integer_class.hpp` and `nothrow_const_operators.hpp`. The style file is the one xstd-ints, xstd-misc and xstd-bits share, byte for byte. The repository-wide reformats are listed in [`.git-blame-ignore-revs`](.git-blame-ignore-revs); `git config blame.ignoreRevsFile .git-blame-ignore-revs` makes a local `git blame` skip them, which GitHub's blame view does unasked. The remaining `// clang-format off` / `// clang-format on` guards are the hand-laid-out test-data tables, which clang-format cannot express; don't add new guards without a comparable reason.
- **Workflow files pass `actionlint`.** The [Actionlint workflow](.github/workflows/actionlint.yml) validates GitHub Actions syntax and expressions.
- **The documented consumption methods work.** The [Consumption workflow](.github/workflows/consumption.yml) builds a consumer using `find_package`, `add_subdirectory`, and `FetchContent`.
- **CodeQL analysis is clean.** The [CodeQL workflow](.github/workflows/codeql.yml) runs the C/C++ `security-extended` query suite.

Match the surrounding code's style by eye where `.clang-format` doesn't have an opinion, including the Boost Software License header comment at the top of every source and workflow file.

## The CI matrix

The matrix follows the channel model used by [apt.llvm.org](https://apt.llvm.org/): **stable** is the established
release, **qualification** the newest release still being qualified, and **development** the current development
branch. These are tested across the three main compiler families, the three main standard libraries and the three
main desktop platforms, with MinGW, Apple Clang and Clang-CL filling out the remaining combinations. The
[README](README.md#continuous-integration) records the versions assigned to each channel.

`Apple Clang` has no `Development` entry because Apple doesn't publish Apple Clang dev snapshots the way LLVM does; that row tests the latest stable Xcode release from each of the two supported series. `MinGW` has none either: WinLibs publishes no GCC trunk build between stable branches, and the shared workflow drops that rung with a notice rather than failing, so the row names the two that actually run.

The `s390x` row is the one big-endian leg: GCC 15's s390x cross compiler, in Debug, with the
tests run under QEMU's user-mode emulator. Emulation is several times slower than native, yet
it runs on every pull request, and the weekly canary dispatches it on `main`.

The `Android` row builds with NDK r30 for arm64-v8a at API 35, 36 and 37, Android 15, 16 and 17, in Debug at
`-O1`: each level's bionic declarations and the NDK's libc++, with the tests statically linked and run under QEMU's
user-mode emulator rather than on a device. The `iOS` row builds for the iOS Simulator at the deployment targets of
iOS 18, 26 and 27, which turn libc++'s availability markup on, each with the newest Xcode on the macOS image that
carries that release's simulator, and runs the tests on that release's own runtime. Both run on every pull request,
and the weekly canary dispatches them on `main`.

The `Web` row runs one Emscripten release on the stable rung, in Debug: wasm32 under node,
where `size_t` is 32 bits but 64-bit integers keep their 8-byte alignment. The GCC workflow
adds a second 32-bit leg, i686 with GCC `-m32`, where `size_t` is 32 bits and there is no
`__int128`. The MSVC workflow adds a third, x86 with VS 2026 in Debug and Release, where
`xstd::uint128` is the MSVC STL's portable 128-bit class and the bit permutations take their
portable kernels. One more GCC leg runs the trunk snapshot in C++29 mode,
`-std=gnu++2d`, the one mode in which libstdc++ declares `shl` and `shr`: it is where the
overloads forwarding to `<bit>` compile and their agreement tests run.

The tests compile in the library's strictly conforming dialect wherever that
dialect keeps the 128-bit column. `<bit>`'s functions take
`std::unsigned_integral`, which libstdc++ 15 and older grant `unsigned __int128`
only outside `__STRICT_ANSI__`; there `xstd::uint128` would drop out of the bit
functions' instantiation lists rather than fail to compile. A configure-time
probe asks the toolchain whether strict mode drops the type, and only where it
does, on libstdc++ 15 whether under GCC or Clang, do the tests, the fuzz targets
and the mutation build compile as `gnu++23`. libstdc++ 16 and later, libc++,
MSVC and the 32-bit legs build them strictly.

## Test suite requirements

Keep a focused test source for each public function, concept, and trait, mirroring its header path under `test/src/`. A source matching an umbrella header (for example, `cstdlib.cpp`, `concepts.cpp`, or `type_traits.cpp`) tests only identities that span several focused facilities. Integer-generic tests use the signed, unsigned, or combined exact-width type tuples in `test/include/test/exact_width_types.hpp` so the standard, xstd, optional third-party, and compiler bit-precise implementations stay in the same test matrix.

Every precondition the library checks with `assert` is held by a death test as well: a source under `test/death/`, at its header's path as under `test/src/` and named for the mistake, whose `main` makes one call that violates it. [`test/death/expect_assert.cmake`](test/death/expect_assert.cmake) runs each as its test launcher and passes it only when the process fails an assert under `xstd/ints/`, so a call that returns, or a sanitizer that stops it first, fails the test. They exist only where `assert` does: CMake registers them where neither `CMAKE_CXX_FLAGS` nor the build type's flags define `NDEBUG`, as in a Debug build, and not on Windows or under a multi-config generator. `ctest --test-dir build -R '^death\.'` runs them alone.

The library itself has no dependencies outside `<xstd/ints/ext/>`, whose headers each need the library they adapt - see [README.md](README.md). Its test suite has more, and none of those are needed to *use* xstd:

| Tool | Needed for | Notes |
| :--- | :--------- | :---- |
| A conforming C++23 compiler | everything | Same requirement as the library; see the table in [README.md](README.md) for the versions under CI |
| [CMake](https://cmake.org/) 3.30+ | configuring and building | `cmake_minimum_required` in [`CMakeLists.txt`](CMakeLists.txt); CTest ships with it. Noble's is 3.28; `setup-toolchain.sh` installs the version the workflows pin, from [`tools/cmake-requirements.txt`](tools/cmake-requirements.txt) |
| [Boost.Test](https://www.boost.org/doc/libs/latest/libs/test/) 1.70+ | the unit tests under `test/src/` | 1.70 introduced arbitrary type-list support for `BOOST_AUTO_TEST_CASE_TEMPLATE`, which the tests use with `std::tuple`; declared under the opt-in `test` feature of the checked-in [`vcpkg.json`](vcpkg.json) manifest, which the `*-vcpkg` presets select from a `VCPKG_ROOT`-configured vcpkg, or install it with your system package manager |
| [Boost.Int128](https://github.com/cppalliance/int128) | testing the integer-class extension points against a type from outside the library, and the `<xstd/ints/ext/boost/int128.hpp>` associations that pair it | Optional, and resolved without a manual step: `test/CMakeLists.txt` uses an installed copy where `find_package(boost_int128 CONFIG)` finds one and otherwise fetches a pinned commit from GitHub, as CI does: it is a pre-release library, in no Boost release yet. Configure with `-DXSTD_INTS_TEST_FETCH_BOOST_INT128=OFF` to build offline without it; the affected cases then run over xstd's own types alone |
| [Abseil](https://github.com/abseil/abseil-cpp) | testing the same extension points against a type that declares no `noexcept` anywhere, and the `<xstd/ints/ext/absl/int128.hpp>` associations that pair it | Optional, and resolved the same way: an installed copy where `find_package(absl CONFIG)` finds one, and otherwise a pinned release tag, of which only `absl/numeric/int128.cc` is compiled. Configure with `-DXSTD_INTS_TEST_FETCH_ABSL_INT128=OFF` to build offline without it; the affected cases then do not run, no other type in the suite leaving `noexcept` off |
| [Boost.Hash2](https://www.boost.org/doc/libs/latest/libs/hash2/) | testing `<xstd/ints/ext/boost/hash2.hpp>`, and the `<xstd/ints/ext/boost.hpp>` umbrella that exports it | Optional: `test/CMakeLists.txt` uses an installed copy where `find_package(boost_hash2 CONFIG)` finds one - Boost ships it from 1.88, and the `test` feature of [`vcpkg.json`](vcpkg.json) names it - and fetches nothing otherwise, its own Boost dependencies being too many to fetch alone; the hashing cases then do not run |
| [gcovr](https://gcovr.com/) | reproducing the coverage gate | Pinned by hash in cpp-ci's `install-gcovr` action, which the coverage job runs; `setup-toolchain.sh` installs it from there, and `tools/ci-local.sh coverage` runs the gate |
| `clang-tidy` and `run-clang-tidy` | reproducing the clang-tidy gate | Only for the workflow below |
| `clang-format` 22+ | the formatting gate | Run `clang-format -i` on changed files before pushing; older versions rewrite the requires-expressions in `concepts/` |
| [FileCheck](https://pypi.org/project/filecheck/) | the codegen tests | The pure-Python port of LLVM's, pinned by hash in [`tools/filecheck-requirements.txt`](tools/filecheck-requirements.txt), which `setup-toolchain.sh` installs; LLVM's own `FileCheck` reads the same directives |
| [MkDocs Material](https://squidfunk.github.io/mkdocs-material/) | building the documentation site | Hash-pinned in [`tools/mkdocs-requirements.txt`](tools/mkdocs-requirements.txt); `ci-local.sh`'s site leg installs it into a virtual environment of its own |

### Layout and naming

The test tree mirrors the header tree, and `test/CMakeLists.txt` fails configuration if it ever stops doing so: `include/xstd/ints/limits/numeric_limits.hpp` is answered by `test/src/ints/limits/numeric_limits.cpp`. The rule runs one way: every public header needs a source, `detail/` excepted, being machinery rather than interface, exercised through the public header that includes it. It does not forbid a source that answers no header.

**Suites nest directory-wise.** One `BOOST_AUTO_TEST_SUITE` per path component under `test/src/`, the file stem included, each component PascalCased. That makes the suite path the CTest target id, so a failing target says where to look: `test/src/ints/limits/numeric_limits.cpp` is the target `ints.limits.numeric_limits`, in the suites `Ints` / `Limits` / `NumericLimits`.

**Cases are declarative.** A case name is a sentence about what holds, with the thing under test as the implied subject: `TheWidestTypeReachesEveryModule`, `DelegatesToTheStandardDomain`, `SaysNothingOutsideThatDomain`. A name that only says which members were exercised (`Observers`, `Operators`, `Constructors`) names where the test looked rather than what it claims, and reads as nothing at all in a failure log. A conformance check may be the predicate itself, since that already is the claim: `IsRegular`, `IsTrivial`.

## Getting a toolchain

Ubuntu 24.04 ships GCC 13, clang 18, CMake 3.28 and Boost 1.83, and none of them is what CI builds with: GCC 13
rejects `-std=c++2c`, `CMakeLists.txt` asks for CMake 3.30, clang-format before 22 reads `{ a * b }` in a
requires-expression as a pointer declaration, so it calls files dirty that are clean against
[`.clang-format`](.clang-format), and Boost 1.83 has neither the [Boost.Align](https://www.boost.org/doc/libs/latest/libs/align/) package the test suite asks for nor
[Boost.Hash2](https://www.boost.org/doc/libs/latest/libs/hash2/). [`tools/setup-toolchain.sh`](tools/setup-toolchain.sh) brings a container as close to the GitHub Actions
ladders as an Ubuntu box gets, every rung of [README.md](README.md)'s matrix and the Boost CI resolves. It runs cpp-ci's
own `tools/setup-toolchain.sh`, from a checkout at the commit the workflows pin that
[`tools/cpp-ci.sh`](tools/cpp-ci.sh) fetches once into `~/.cache/cpp-ci`, so the rungs come from the same toolchain table
CI's jobs read, and adds what is this repository's own:

- GCC 15 and 16 from the Ubuntu toolchain PPA, and the GCC trunk snapshot the development rung uses, as `g++-17`;
- clang 22, 23 and trunk, as `clang++-24`, each with its clang-tidy, and clang-format 22 and libc++ 22, from apt.llvm.org;
- GCC 15's 32-bit multilib, for the i686 leg;
- the same clang-format 22 as an unversioned `clang-format`, FileCheck, gcovr and CMake, from PyPI, pinned by hash;
- actionlint at the release the actionlint job installs, checked against its published SHA-256;
- vcpkg at the commit CI's jobs check out, for `CI_LOCAL_DEPS=vcpkg`;
- Boost 1.92's Align, Hash2 and Test, built by GCC 15 from Boost's CMake release tarball, checked against the SHA-256
  Boost publishes, into `/usr/local`.

```sh
tools/setup-toolchain.sh
```

apt's libc++ packages exclude one another, so libc++ stays at 22; the script names the command that swaps in another
for a libc++ leg of a newer rung. The script is idempotent, so re-running it on a warm container is safe.

`tools/setup-toolchain.sh --stable` installs the stable rung alone: GCC 15, clang 22 with its clang-tidy and libc++,
clang-format 22 and the tools, but no Boost. The codegen, benchmark, exhaustive and proof workflows build on that rung and
nothing else, so they call it that way rather than spend minutes on the rest.

In a [Claude Code cloud](https://code.claude.com/docs/en/claude-code-on-the-web) environment, the environment's
setup script runs it, so every session starts with the rung already in place. That field holds a script rather than
a command, and it runs from outside the checkout, so it needs a shebang and an absolute path:

```sh
#!/usr/bin/env bash
set -euo pipefail
for dir in /home/user/*/; do
        script="${dir}tools/setup-toolchain.sh"
        if [ -x "$script" ]; then
                exec "$script"
        fi
done
echo "setup-toolchain.sh not found in any checkout under /home/user" >&2
exit 1
```

The field is configured on the environment, not in this repository, and one environment serves every repository it
opens — so each of them needs this script at this path.

## Building and testing locally

Two paths, and which one you want depends on whether you are developing xstd-ints or only checking that it configures, installs and consumes. The library is header-only, so without the tests there is nothing to find and nothing to compile:

```sh
cmake --preset no-tests
cmake --build --preset no-tests
```

The full suite needs [Boost.Test](https://www.boost.org/doc/libs/latest/libs/test/), from the table above, and a compiler from the ladders. Name it: on Ubuntu 24.04 the default `c++` is GCC 13, which rejects `-std=c++2c`. With what `setup-toolchain.sh` installs, no vcpkg is needed:

```sh
cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-15
cmake --build build --parallel
ctest --test-dir build --output-on-failure --parallel
```

The repository also provides CMake presets for common local configurations. They name no compiler, so `CXX` picks it on the first configure:

```sh
CXX=g++-15 cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

The Boost.Test that `setup-toolchain.sh` builds is GCC 15's, and serves the released rungs, GCC 15 and 16 and clang 22 and 23. A compiler on another standard library, or on the trunk snapshot's libstdc++, needs a Boost.Test built against it: linked with libc++ or with GCC 17's libstdc++, GCC 15's fails before the first test, on a corrupted parameter. CI gets one from vcpkg, which builds Boost with the compiler under test. Locally, cpp-ci's `tools/boost-test.sh` builds the framework from the installed headers with the compiler and flags given, in about a minute, and prints the `-D` that makes the suite use it; `ci-local.sh` does this for each such leg:

```sh
cmake -S . -B build-libcxx -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS=-stdlib=libc++ \
      "$("$(tools/cpp-ci.sh)/tools/boost-test.sh" build-boost-test-libcxx clang++-22 -stdlib=libc++)"
```

The `*-vcpkg` presets additionally resolve the Boost dependencies through vcpkg, using the toolchain at `VCPKG_ROOT`:

```sh
cmake --preset dev-vcpkg
cmake --build --preset dev-vcpkg
ctest --preset dev-vcpkg
```

Those dependencies are the test suite's rather than the package's, and [`vcpkg.json`](vcpkg.json) says so: `test` is a feature and not a *default* feature, so an ordinary manifest-mode install of xstd-ints resolves no Boost at all. Whoever wants the tests names the feature. The `*-vcpkg` presets do it through `VCPKG_MANIFEST_FEATURES`; the CI stubs do it through `vcpkg_features`, which every shared workflow that installs dependencies hands to both the `vcpkg install` step and the configure line. Nothing in the manifest pins a `builtin-baseline`, so the version each dependency resolves to is whatever the vcpkg checkout at `VCPKG_ROOT` carries; pin that checkout if you need one build to reproduce another.

Before a push, [`tools/ci-local.sh`](tools/ci-local.sh) runs the CI jobs' Linux legs on what `setup-toolchain.sh` installs, so a change fails here, fast, rather than after hours in CI's queue. The legs from cpp-ci's shared workflows run through cpp-ci's `tools/ci_local.py`, from the same pinned checkout, which reads them from this repository's workflow stubs, so a leg a stub adds or drops is added or dropped here too; the jobs this repository defines itself, audit, site and codegen, run in `ci-local.sh` beside them:

- the format gate, actionlint and the audit, and the site, built as the Pages workflow builds it;
- the suite on GCC 15, 16 and 17-SVN, and on clang 22, 23 and 24-SVN, each clang on its own rung's libstdc++;
- the libc++ 22, i686 and BMI2 legs, and GCC 17-SVN in C++29 mode;
- clang-tidy 22, 23 and 24-SVN, with the clang-tidy job's passes;
- the codegen tests on GCC 15 and clang 22, libstdc++'s and libc++'s tests of what xstd mirrors on GCC 15 and clang 22 with libc++, with the MSVC STL's beside each, GCC trunk's on GCC 17-SVN, and the three consumption models;
- the coverage gate, gcovr over GCC 15's instrumented suite at 100% of lines and branches;
- the sanitizer ladder's legs on the stable rung: ASan and LSan, and UBSan, on GCC 15; ASan on clang 22 with libc++; UBSan and implicit conversions on clang 22.

Legs run cheapest first, so a formatting slip fails in seconds, and the run stops at the first failure; `--keep-going` runs them all regardless. `--quick` is the set to pass before a commit, and a full run is the one to pass before a push or a pull request. Each leg logs to `build/ci-local/<leg>.log`, and the run ends in one line per leg. The suite legs build in Debug where the stub lists it, as the pull-request ladders do.

The dependencies come from what `setup-toolchain.sh` installs, the Boost in `/usr/local`, and a leg on libc++, on the trunk snapshot's libstdc++ or on i686 builds a Boost.Test of its own first. That works on a machine whose network refuses the source archives vcpkg's Boost ports download, as a Claude Code cloud container's does. `CI_LOCAL_DEPS=vcpkg` resolves them through vcpkg instead, as CI does. `CPP_CI_DIR` runs a cpp-ci checkout of your own in place of the pinned one, to try a cpp-ci change against this repository before it lands.

```sh
tools/ci-local.sh --quick          # before a commit
tools/ci-local.sh                  # before a push or a pull request
tools/ci-local.sh gcc-17-svn clang-tidy-24-svn   # the legs named
tools/ci-local.sh --list           # every leg, in the order a full run takes them
```

MinGW, Android, Apple Clang, iOS, clang-cl and MSVC have no Linux equivalent, and Emscripten, CodeQL, s390x and the libc++ and sanitizer legs above the stable rung stay CI's; `--list` names the legs a full run takes. The
coverage and clang-tidy gates are also given on their own below.

### Reproducing the coverage gate

```sh
tools/ci-local.sh coverage
```

The leg builds and runs the suite on GCC 15 at `-O0` with `--coverage`, then runs cpp-ci's own gate. By hand, the same
steps are:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="--coverage -O0 -g" -DCMAKE_EXE_LINKER_FLAGS="--coverage"
cmake --build build
ctest --test-dir build --output-on-failure
sha="$(grep -m1 -oE 'rhalbersma/cpp-ci/[^@ ]+@[0-9a-f]{40}' .github/workflows/coverage.yml | sed 's/.*@//')"
curl -fsSL "https://raw.githubusercontent.com/rhalbersma/cpp-ci/${sha}/.github/actions/gcovr/gcovr.sh" -o build/gcovr.sh
GCOV=gcov EXCLUDE='test/.* build/.* examples/.*' bash build/gcovr.sh
```

The last three lines run cpp-ci's own gate, `.github/actions/gcovr/gcovr.sh`, at the commit the Coverage workflow
pins, with the `exclude` its stub passes, so the exclusion patterns and bars are the workflow's rather than a copy of
them. `GCOV` names the gcov matching the compiler that built the tests.

### Reproducing the clang-tidy gate

`tools/ci-local.sh clang-tidy-22` runs the clang-tidy job's passes on the stable rung. By hand, over the generated
per-header units:

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
run-clang-tidy -quiet -p build "$PWD/build/test/header_self_sufficiency/.*"
```

### Building the documentation

[`mkdocs.yml`](mkdocs.yml) serves the README as the site's index and the pages under `doc/` beside it, leaving out the
WG21 papers and the ideas kept there, and [`tools/mkdocs_hooks.py`](tools/mkdocs_hooks.py) points each relative link,
written for GitHub, at the page the site serves for it, or at its file on GitHub. The hook also fails the build on a
citation left unlinked in prose: a section of the working draft, such as `[iterator.concept.winc]/3`, links to it at
[eel.is/c++draft](https://eel.is/c++draft/), a WG21 paper to its [cplusplus/papers](https://github.com/cplusplus/papers)
issue (`wg21.link/P3104/github` finds it), and a paper without one, or an N-numbered document, to `wg21.link`. A Boost
library links to its documentation under `boost.org/doc/libs/latest/`. The hook warns, which `--strict` makes a failure, on a list item, or a block continuing
one, indented one to three spaces, which the site would render outside the list it belongs to. To preview the site as it is edited:

```sh
python3 -m venv build/mkdocs && build/mkdocs/bin/pip install --require-hashes -r tools/mkdocs-requirements.txt
build/mkdocs/bin/mkdocs serve --strict
```

## Fuzzing

The tests sweep fixed values and a seeded random sample; the libFuzzer targets under [`test/fuzz/`](test/fuzz) search for the inputs they miss, one per header family. `fuzz_bit_permutation` reads a source and a mask from its input bytes and checks, at one `std::size_t` block, that both portable expansions agree and each round-trips with the portable compression, that every overload of PEXT and PDEP agrees with those kernels and round-trips on its own, and that the portable selects and the ones through PDEP find the source's one and its zero of every rank where the oracles do. It then reads the same bytes at every width from 8 bits up, through `unsigned _BitInt(147)` where the compiler has it, and checks that `bit_compress` and `bit_expand` agree with their oracles and undo each other, that `bit_select_one` agrees with its oracle and inverts rank, as a masked `popcount` and as `bit_rank_one`, at the source's lowest and highest ones and at the rank the mask's population names, that `bit_select_zero` agrees with its oracle, with `bit_select_one` of the complement and with `bit_rank_zero` at the same three ranks of the source's zeros, and that `bit_reverse` and `bit_repeat` agree with theirs, the period one more than the mask's population. The checks live in [`test/include/test/bit/permutation_properties.hpp`](test/include/test/bit/permutation_properties.hpp) and [`test/include/test/bit/select_properties.hpp`](test/include/test/bit/select_properties.hpp), which the unit tests run as well; a failing one aborts.

The other four read each operand as an anchor byte, choosing zero, the type's minimum or its maximum, plus a 32-byte little-endian offset that wraps at the type's width. The same input therefore lands on every width's boundary at once: `INT_MIN / -1` is one seed, not one per type. They run the standard types from 8 to 64 bits, `__int128`, and the bit-precise widths `fuzz_bit_permutation` reads, each signed and unsigned. Signed starts at 4 bits, because the shift oracle halves by dividing by 2, which a signed `_BitInt(2)` cannot hold. Their oracles are computed in `_BitInt(256)` or taken from the unit tests:

| target | checks |
| :-- | :-- |
| `fuzz_div` | `div`, `div_floor`, `div_ceil` and `div_euclid` give the quotient the exact one rounds to, and the remainder that leaves, skipping only a zero denominator and `MIN / -1` |
| `fuzz_shift` | `shl` and `shr` agree with `test::oracle_shift` for `int`, `std::size_t`, `long long` and `std::int8_t` counts, the extremes included; `rotl` and `rotr` agree with `test::oracle_rotl` for every `int` count |
| `fuzz_align` | `align_down` and `is_aligned` at every power-of-two alignment up to 2⁶³, and `align_up` wherever its answer fits the type |
| `fuzz_to_chars` | `to_chars` in every base writes the digits long division gives, at buffer lengths from 0 to 255: it fails with `value_too_large` and `ptr == last` when the buffer is short, and writes nothing past its answer or past `last` |

`fuzz_to_chars` found a bug in its first run. For a bit-precise type narrower than 6 bits, `to_chars` converted the base to the type's own unsigned counterpart, which wraps base 16 to 0 in `unsigned _BitInt(4)`. `to_chars(first, last, xstd::bit_uint<4>{15}, 16)` reported `value_too_large` into a 1-character buffer, and divided by zero into a longer one.

It needs clang, which is what ships libFuzzer. `XSTD_INTS_BUILD_FUZZERS` is off by default and independent of `BUILD_TESTING`. On x86-64, `XSTD_INTS_FUZZ_BMI2` is on by default and builds the targets with `-mbmi2`, so they run only on a processor with BMI2:

```sh
cmake -S . -B build-fuzz -DCMAKE_CXX_COMPILER=clang++-22 -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_FUZZERS=ON
cmake --build build-fuzz --parallel 2
mkdir -p corpus && build-fuzz/test/fuzz/fuzz_div -max_total_time=120 corpus test/fuzz/corpus/fuzz_div
```

The targets are built with ASan and UBSan, and `XSTD_INTS_FUZZ_COMPILE_OPTIONS` and `XSTD_INTS_FUZZ_LINK_OPTIONS` replace those flags. The first directory on the command line receives what the run discovers; the checked-in seeds under `test/fuzz/corpus/<target>/` are read but left alone. A crash is written as `crash-<sha1>` in the working directory, and reproduces by passing that file to the target binary. With `BUILD_TESTING` on as well, CTest replays each seed corpus once as `fuzz.<target>`. A seed named `regression-...` is a minimized input that once found a bug, and stays to keep it found.

[ClusterFuzzLite](https://google.github.io/clusterfuzzlite/) runs the same targets in CI, built by [`.clusterfuzzlite/build.sh`](.clusterfuzzlite/build.sh) in the OSS-Fuzz builder image: [`cflite_pr.yml`](.github/workflows/cflite_pr.yml) for five minutes on every pull request, under ASan and UBSan, and [`cflite_batch.yml`](.github/workflows/cflite_batch.yml) nightly for half an hour, each budget split across the targets, keeping the corpus it grows. A crash fails the job and is uploaded as an artifact.

The unit tests reach PEXT and PDEP only where the build targets BMI2, so [`gcc.yml`](.github/workflows/gcc.yml) and [`clang.yml`](.github/workflows/clang.yml) each add a leg at `-march=x86-64-v3` on the stable rung; every other leg runs the portable kernels.

## Codegen tests

The unit tests and the fuzzer check that the intrinsic kernels agree with the portable ones, which they must, and which also means a detection macro that stops firing goes unseen: the portable kernel answers, every value stays right, and every test stays green. The codegen tests close that gap. Each function in [`test/codegen/`](test/codegen) wraps one public call at a fixed width; CTest compiles the file to assembly once per target configuration, with `-std=c++23 -O2 -DNDEBUG` as a consumer builds, and FileCheck reads it against the directives above each function, under the prefixes that configuration names:

| Configuration | Flags | Expected |
| :--- | :--- | :--- |
| `x86-64` | `-march=x86-64` | no `pext` or `pdep`; the 128-bit `bit_reverse` without a branch, in this and every x86-64 configuration below |
| `bmi2` | `-mbmi2` | `bit_compress` a `pext` and `bit_expand` a `pdep`, neither with a branch; `bit_select_one` and `bit_select_zero` through `pdep` |
| `x86-64-v3` | `-march=x86-64-v3` | as `bmi2`, and `bit_select_one` and `bit_select_zero` each a `pdep` followed by `tzcnt` with no branch, `tzcnt` being BMI1's |
| `gfni` | `-mgfni` | `bit_reverse` a `gf2p8affineqb` and a `bswap`, twice that for 128 bits, without a branch |
| `bdver4`, `znver1`, `znver2` | `-march=` each | no `pext` or `pdep`, BMI2 enabled but microcoded there |
| `bmi2-excluded` | `-march=znver2` | the `x86-64-v3` checks **rejected**, which proves they see the kernels gone while BMI2 is still enabled |
| `armv8-a` | `-march=armv8-a` | `bit_reverse` an `rbit`, two for 128 bits, without a branch |

[`test/codegen/alignment.cpp`](test/codegen/alignment.cpp) puts `align_up` and `align_down` beside the complement idiom they decline, and its tests require each pair to compile to the same instructions, as often each, in whatever order and registers the compiler picks. The x86-64 configurations run on an x86-64 host and `armv8-a` on an AArch64 one; nothing cross-compiles. They need GCC or Clang with its GNU-style driver, and no Boost:

```sh
tools/setup-toolchain.sh
cmake -S . -B build-codegen -DCMAKE_CXX_COMPILER=clang++-22 -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_CODEGEN_TESTS=ON
ctest --test-dir build-codegen --output-on-failure
```

Each test leaves its assembly beside it as `build-codegen/test/codegen/<source>.<configuration>.s`. The [Codegen workflow](.github/workflows/codegen.yml) runs them with GCC 15 and Clang 22 on `ubuntu-24.04` and `ubuntu-24.04-arm`.

## Standard library test suites

libc++, libstdc++ and the MSVC STL each test their standard library against the standard's paragraphs, written by people with no stake in xstd. [`test/std-test-suite/`](test/std-test-suite) runs all three suites' tests against xstd's functions through cpp-ci's [`std_test_suite`](https://github.com/rhalbersma/cpp-ci#standard-library-test-suites) adapter, which fetches each suite at the tag its stable rung pins, `llvmorg-22.1.8` for clang, `releases/gcc-15.2.0` for gcc and `vs-2022-17.14` for msvc, sparse and shallow, and rewrites a copy of each test in the build tree. The cpp-ci commit is the one [`.github/cpp-ci.toml`](.github/cpp-ci.toml) pins, read from that file, so moving the pin moves the suites. Each suite checks its own library's choices as well as the standard's, so each runs on the library it is written for: the MSVC STL's alone under MSVC, libc++'s where the build's standard library is libc++, libstdc++'s otherwise. The MSVC STL's tests reach none of its internals, so on Linux they run beside either of the other two too, on the stable rung, the only one cpp-ci pins them on.

A mapping per suite, [`libcxx.toml`](test/std-test-suite/libcxx.toml), [`libstdcxx.toml`](test/std-test-suite/libstdcxx.toml) and [`msvc-stl.toml`](test/std-test-suite/msvc-stl.toml), takes the directories that test what xstd mirrors, keeps the files that name it, and rewrites each `std::` spelling of it to `xstd::`. Where xstd departs from what a test asserts, the mapping replaces or drops that one line, or expects the whole file to fail, and names the departure. An upstream edit to a mapped file fails configuration, so it is reviewed rather than carried.

`xstd::div` has no test to run. libc++'s `support.runtime/cstdlib.pass.cpp` and libstdc++'s `26_numerics/headers/cstdlib/` check only that `std::div` is declared and that `div_t`, `ldiv_t` and `lldiv_t` have `quot` and `rem` members, which `xstd::div_result` does not mirror. The MSVC STL's tests call `div` once, as a helper in a `vector<bool>` test.

### libc++

| libc++ directory | Tests | xstd |
| :-- | --: | :-- |
| `numerics/bit/` | 12 | `bit_ceil`, `bit_floor`, `bit_width`, `byteswap`, `countl_one`, `countl_zero`, `countr_one`, `countr_zero`, `has_single_bit`, `popcount`, `rotl`, `rotr` |
| `numerics/c.math/abs.pass.cpp` | 1 | `abs` |
| `utilities/meta/meta.trans/meta.trans.sign/` | 2 | `make_signed`, `make_unsigned` |
| `utilities/meta/meta.unary/meta.unary.prop/` | 2 | `is_signed`, `is_unsigned` |
| `language.support/support.limits/limits/` | 34 | `numeric_limits` |
| `utilities/charconv/charconv.to.chars/` | 1 | `to_chars`, through the support header `charconv_test_helpers.h` |
| `concepts/concepts.lang/concepts.arithmetic/` | 3 | `integer`, `signed_integer`, `unsigned_integer` |

All 55 run, their negative cases included: `bool`, the character types, the signed types, enumerations and class types must stay out of the bit functions. libc++ cannot name the types xstd implements itself, so after its own assertions each bit test and `abs.pass.cpp` run them again over the bit-precise widths 8, 9, 17, 33, 65, 127, 128, 129 and 256, `boost::int128::uint128` and `int128`, and `absl::uint128` and `int128`. [`xstd_types.hpp`](test/std-test-suite/include/xstd_types.hpp), the prelude every test includes, lists them; `absl::uint128` is left out of the constant-evaluated runs, since its operators are not `constexpr`. The departures:

- `bit_ceil.pass.cpp`'s `LIBCPP_ASSERT_NOEXCEPT` is dropped: [[bit.pow.two]](https://eel.is/c++draft/bit.pow.two) gives `bit_ceil` a precondition and no `noexcept`, which libc++ adds as an extension.
- The other bit tests' `noexcept` assertions become `noexcept(xstd::f(T())) == xstd::nothrow_const_operators<T>`: `noexcept` for the standard types and Boost's, not for `absl::uint128`, whose operators declare none.
- The five counting tests and `bit_width.pass.cpp` assert a result of type `int`; the mapping expects `std::size_t`, the type xstd's counts have.
- `abs.pass.cpp` drops the plain `char` case and the three floating-point ones, since `xstd::abs` takes an `integer`; its return type, the promoted one, is [[c.math.abs]](https://eel.is/c++draft/c.math.abs)'s.
- The concepts tests expect `bool` and the six character types to be integers, as [[basic.fundamental]](https://eel.is/c++draft/basic.fundamental) makes them integral, or to follow their signedness; the mapping expects each to be turned away instead. `xstd::integer` is P3701R0's boundary, a type that is one half of its own signed and unsigned pair, which none of them is. The rest hold as written: every standard and extended integer type admitted, with its qualifiers, and `void`, the floating-point types, references, pointers, enumerations and classes refused.

Every `std::to_chars` call in `charconv.to.chars/integral.pass.cpp` sits in the support header `charconv_test_helpers.h`, which the mapping's `support` key names: the adapter rewrites a copy of it as it does a test and puts the copy ahead of the original on the include path.

### libstdc++

| libstdc++ directory | Tests | xstd |
| :-- | --: | :-- |
| `26_numerics/bit/` | 14 | `bit_ceil`, `bit_floor`, `bit_width`, `byteswap`, `countl_one`, `countl_zero`, `countr_one`, `countr_zero`, `has_single_bit`, `popcount`, `rotl`, `rotr` |
| `26_numerics/headers/cstdlib/` | 5 | `abs` |
| `20_util/to_chars/` | 6 | `to_chars` |
| `20_util/is_signed/`, `20_util/is_unsigned/` | 4 | `is_signed`, `is_unsigned` |
| `20_util/make_signed/`, `20_util/make_unsigned/` | 8 | `make_signed`, `make_unsigned` |
| `18_support/numeric_limits/` | 7 | `numeric_limits` |
| `std/concepts/concepts.lang/concept.arithmetic/` | 3 | `integer`, `signed_integer`, `unsigned_integer` |

All 47 build and the 8 runnable ones run. `bit_ceil_neg.cc` is expected to abort, as libstdc++'s own `dg-xfail-run-if` says: `bit_ceil` past the largest power of two breaks its precondition, and xstd's `assert` catches it. GCC 15 has no `_BitInt` in C++, so the bit-precise widths run on libc++ alone. The departures:

- `bit_ceil.cc`'s `static_assert( noexcept(std::bit_ceil(x)) )` is dropped, as for libc++.
- `bit_ceil.cc` and `bit_ceil_neg.cc` discard `bit_ceil`'s result in three places, which xstd marks `[[nodiscard]]`, as libc++ does; the mapping casts each to `void`.
- `lwg3656.cc` asserts that `bit_width` returns `int`; the mapping expects `std::size_t`, as for libc++.
- `byteswap.cc`'s `static_assert` on `byteswap<volatile uint32_t>` is dropped: [[expr.const]](https://eel.is/c++draft/expr.const) makes no read of a volatile object a constant expression. GCC lets its own `std::byteswap` make one; Clang rejects that line for `std::byteswap` too.
- `dr2735.cc` drops the plain `char` case, as for libc++, and `dr2192.cc`, which asks `abs` for the three floating-point types and nothing else, is expected not to compile.
- `dr2192_neg.cc` and the two `typedefs_neg.cc` are expected not to compile, as libstdc++'s are, but with other diagnostics than their `dg-error` lines ask for: `xstd::abs` refuses `abs(0u)` by its constraint rather than as an ambiguous call, and `xstd::make_signed` and `make_unsigned` name no type outside their domain rather than being incomplete.
- `to_chars/103955.cc` writes a `double` and is expected not to compile: [[charconv.to.chars]](https://eel.is/c++draft/charconv.to.chars)'s floating-point overloads stay `<charconv>`'s.
- The concepts tests turn `bool` and the character types away, as for libc++.
- `to_chars/3.cc` writes `char16_t`, `char32_t` and `wchar_t`, which the standard's overloads reach only by promoting them to `int`, and is expected not to compile: `xstd::to_chars` takes the integer types and `char`.

### MSVC STL

| MSVC STL directory | Tests | xstd |
| :-- | --: | :-- |
| `P0553R4_bit_rotating_and_counting_functions/` | 1 | `countl_one`, `countl_zero`, `countr_one`, `countr_zero`, `popcount`, `rotl`, `rotr` |
| `P0556R3_bit_integral_power_of_two_operations/` | 1 | `bit_ceil`, `bit_floor`, `bit_width`, `has_single_bit` |
| `P1272R4_byteswap/` | 1 | `byteswap` |
| `Dev11_0272959_make_signed/` | 1 | `make_signed`, `make_unsigned` |

The tests call what they test unqualified, under a using-directive for `std`, so the mapping rewrites each unqualified name to `xstd::`. All four build and the three runnable ones run, on the stable rung's three legs: libstdc++, libc++ and MSVC. After its own types, `P0556R3` runs again over the bit-precise widths and `boost::int128::uint128`, the unsigned types with `constexpr` operators, since every check in it is also constant-evaluated. `P0553R4` keeps to the standard types: its rotation patterns are 64-bit constants and assume a width divisible by four. The departures:

- The tests are written for Windows, whose LLP64 model has a 32-bit `long`, and for MSVC's 16-bit `wchar_t`. Under LP64, as on Linux, the mapping replaces each such expectation with the LP64 answer, and with the 32-bit `wchar_t`'s where `wchar_t` is that wide; on Windows, under MSVC or MinGW, the test's own expectation stands: `make_signed` and `make_unsigned` of `wchar_t` and of the enumerations over `wchar_t`, `long`, `unsigned long`, `long long` and `unsigned long long`, and `byteswap` of `wchar_t`, `long` and `unsigned long`. [[meta.trans.sign]](https://eel.is/c++draft/meta.trans.sign) picks the lowest-ranked type of an enumeration's size, which under LP64 is `long`.
- `P0556R3`'s assertion that `bit_width` returns `int`, for LWG 3656, expects `std::size_t`, as for libc++.
- `make_signed` of an enumeration over `bool` is left out under libc++, whose `std::make_signed` rejects what [[meta.trans.sign]](https://eel.is/c++draft/meta.trans.sign) admits, and `xstd::make_signed` delegates to it there.

Three tests are not taken. `P0898R3_concepts` tests `integral` and its refinements, but its support header includes the MSVC STL's own `<yvals_core.h>`, which the libstdc++ and libc++ legs lack. `P0067R5_charconv` writes integers and floating-point values with the same `to_chars` in one file, and `xstd::to_chars` writes integers only. `VSO_0000000_type_traits` checks `is_signed` and `is_unsigned` in three of its 1473 lines, all of them for `void`.

### GCC trunk

GCC trunk tests what no release has yet: P3104's `bit_compress`, `bit_expand`, `bit_repeat` and `bit_reverse` in `26_numerics/bit/bit.permute/`, and P3793's `shl` and `shr` in `26_numerics/bit/bit.shift/`. Trunk has no tag, so cpp-ci's development gcc rung pins a commit of it, and [`libstdcxx-trunk.toml`](test/std-test-suite/libstdcxx-trunk.toml) maps those two directories alone, leaving the rest to the release's suite. The six are compile tests of C++29, which CMake cannot yet name, so the build passes `-std=gnu++2d` in `CMAKE_CXX_FLAGS`, GNU mode as libstdc++'s own runs use, and the adapter reads the markers against that. All six build with no departure: the expected values, `unsigned __int128` among the types taken, and the types turned away, `bool`, the character types, `float`, pointers, enumerations and classes, and for the permutations the signed types too.

### Running them

They need git, Python 3.11 or later, and Boost.Int128 and Abseil, which CMake finds or fetches as for the unit tests:

```sh
cmake -S . -B build-libcxx -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS=-stdlib=libc++ -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_STD_TEST_SUITES=ON
cmake --build build-libcxx --parallel
ctest --test-dir build-libcxx --output-on-failure

cmake -S . -B build-libstdcxx -DCMAKE_CXX_COMPILER=g++-15 -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_STD_TEST_SUITES=ON
cmake --build build-libstdcxx --parallel
ctest --test-dir build-libstdcxx --output-on-failure

cmake -S . -B build-trunk -DCMAKE_CXX_COMPILER=g++-17 -DCMAKE_CXX_FLAGS=-std=gnu++2d -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_STD_TEST_SUITES=ON -DXSTD_INTS_STD_TEST_SUITE_RUNG=development
cmake --build build-trunk --parallel
```

`test/std-test-suite/std-test-suite/<suite>/manifest.json` under each build tree lists every file under the taken directories with what became of it. The ladders' `std_test_suites` legs run the release suites on every pull request, the Test-suite trunk workflow runs GCC trunk's weekly and requires nothing, and `tools/ci-local.sh std-test-suites-15 std-test-suites-22 libstdcxx-17-svn` runs all of them locally.

## Exhaustive sweeps

At 16 bits every pair of operands can be tried, 2^32 of them, which the unit tests and the fuzzer only sample. Two sweeps under [`test/exhaustive/`](test/exhaustive) try them all, split across the machine's threads, and a third holds xstd to implementations it did not write:

- `exhaustive_bit_permutation` checks every 16-bit source against every 16-bit mask with the fuzzer's own properties: `bit_compress` and `bit_expand` against their oracles and each other, the portable kernels at `std::size_t` width, and, where the build has fast BMI2, `PEXT` and `PDEP` against those kernels.
- `exhaustive_division` checks `div`, `div_floor`, `div_euclid` and `div_ceil` over every `int16_t` and `uint16_t` pair in their domain against their postconditions, which alone determine each result, and folds every numerator, denominator, quotient and remainder into a digest per type and function. Those eight digests must equal [`test/exhaustive/division_digests.txt`](test/exhaustive/division_digests.txt), which [`tools/division_digests.py`](tools/division_digests.py) computes with numpy's own division routines, so the postconditions are held to an implementation xstd did not write.
- `exhaustive_differential` compares the portable kernels with code from elsewhere: [SIMDe](https://github.com/simd-everywhere/simde)'s portable `_pext_u64` and `_pdep_u64` over every 16-bit pair and 2^26 pseudo-random 64-bit pairs, [sux](https://github.com/vigna/sux)'s `select64` with `bit_select_one` at every rank, and, where Clang offers `unsigned _BitInt(1024)`, [Boost.Multiprecision](https://github.com/boostorg/multiprecision)'s `cpp_int` with every `<bit>` function and the four permutations from 129 to 1024 bits. CMake fetches each library, pinned by commit, as headers only; sux needs GCC or Clang, and a comparison whose library is missing is skipped.

They take minutes each and need no Boost:

```sh
cmake -S . -B build-exhaustive -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_EXHAUSTIVE_TESTS=ON
cmake --build build-exhaustive --parallel
ctest --test-dir build-exhaustive --output-on-failure
```

The reference digests need numpy, pinned by hash in [`tools/numpy-requirements.txt`](tools/numpy-requirements.txt), and take several minutes more:

```sh
pip install --user --require-hashes -r tools/numpy-requirements.txt
python3 tools/division_digests.py --check test/exhaustive/division_digests.txt
```

The [Exhaustive workflow](.github/workflows/exhaustive.yml) runs the sweeps weekly, by hand, and on a pull request touching what they cover: GCC 15 with the portable kernels, Clang 22 at `-march=x86-64-v3`, GCC 15 on AArch64 and MSVC on x64, with the digests recomputed beside them. It is not a required check, since its path filter would leave it pending on every pull request it does not cover.

## Proofs

The portable kernels under `include/xstd/ints/bit/detail/portable/` answer every constant expression and every target without the instructions, and the tests and the fuzzer can only sample their 2^128 pairs of inputs. [`test/proofs/`](test/proofs) proves them equal to their specifications for every input, with [Z3](https://github.com/Z3Prover/z3)'s Python bindings, at both widths `std::size_t` has, 32 and 64 bits:

- [`specifications.py`](test/proofs/specifications.py) transcribes what each kernel must compute from its primary source: PEXT and PDEP from the Operation pseudocode of the Intel 64 and IA-32 Architectures Software Developer's Manual, RBIT from the Arm Architecture Reference Manual's ASL, and select from its defining property.
- [`kernels.py`](test/proofs/kernels.py) transcribes each kernel statement by statement, over the word operations of [`operations.py`](test/proofs/operations.py), with each loop given as its parts. Each kernel records what the C++ needs there to be defined: a shift within the width, the select's precondition, a table index in range and a rank that names a one of its byte.
- [`prove.py`](test/proofs/prove.py) proves `block_reverse_by_swaps` directly, and each loop by an inductive invariant: it holds on entry, one pass keeps it while a variable falls, so the loop ends, and on exit it makes the result a closed form that a further claim proves equal to the SDM's pseudocode. `block_select_one_by_broadword` is proved in two parts that meet at its counts, the second a case for each byte and each bit within it, with the `select_in_byte` table standing in by a contract that is checked entry by entry. `block_select_zero_by_broadword` is that kernel over the complement, so one claim covers it: a one selected in `~x` is the zero of that rank in `x`. `block_expand_by_select` relies on the select's proved contract rather than on its code. Three mutants, each a kernel with one deliberate error, must be refuted.
- [`drift.py`](test/proofs/drift.py) holds the models to the C++, since a proof is about the transcription: it runs the compiled kernels through [`drift.cpp`](test/proofs/drift.cpp) on edge values and pseudo-random words and requires every output to equal the model's at the same width. It runs twice where the toolchain can link a `-m32` program, once at the host's 64-bit `std::size_t` and once at 32 bits, so the models of both widths meet a build of their own. `XSTD_INTS_PROOFS_DRIFT_32` is `AUTO` by default; `ON` requires the 32-bit build, as the workflow does after installing `g++-15-multilib`, and `OFF` skips it.

Z3 is pinned by hash in [`tools/z3-requirements.txt`](tools/z3-requirements.txt):

```sh
pip install --user --require-hashes -r tools/z3-requirements.txt
cmake -S . -B build-proofs -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_PROOFS=ON
cmake --build build-proofs
ctest --test-dir build-proofs --output-on-failure --verbose
```

`python3 test/proofs/prove.py --widths 16 --jobs 4` runs every claim at 16 bits in seconds, which is the quick check while editing a kernel or its model. The [Proofs workflow](.github/workflows/proofs.yml) runs both widths weekly, by hand, and on a pull request touching the portable kernels or the proofs. It is not a required check, since its path filter would leave it pending on every pull request it does not cover.

## Mutation tests

[Mull](https://github.com/mull-project/mull) tests the tests: it compiles a mutant into every operator of the portable bit kernels, the shift behind `shl` and `shr`, and `cstdlib/`, and each must make a unit test fail. [doc/mutation.md](doc/mutation.md) says how to run it and how to answer a mutant that survives.

## Benchmarks

What [design.md](doc/design.md) says the bit kernels cost comes from [`benchmark/`](benchmark), not from figures quoted by hand. `bench_bit_permutation` times every kernel in `detail::portable`; `PEXT`, `PDEP`, and `PDEP` followed by `TZCNT` where the build enables BMI2; and the alternatives design.md names as rejected: the mask walk with an `if`, Hacker's Delight's parallel suffix, and [zp7](https://github.com/zwegner/zp7), with `PCLMULQDQ` where the build enables it. A cell is the cost of one call among 4096 independent calls on fixed pseudo-random inputs whose density its row states, the fastest of five passes. Where the system exposes performance counters, cycles and instructions are counted; elsewhere cycles are time at the clock a chain of dependent adds runs at. Every kernel must agree with its table's first on every input before any is timed, and the executable prints a Markdown page that names the compiler, the machine, the flags and the commit. CMake fetches nanobench and zp7, each pinned by commit:

```sh
tools/setup-toolchain.sh
cmake -S . -B build-benchmark -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DCMAKE_CXX_FLAGS=-march=native -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_BENCHMARKS=ON
cmake --build build-benchmark
build-benchmark/benchmark/bench_bit_permutation
```

A run takes about half a minute. One worth keeping goes under [`benchmark/results/`](benchmark/results), a file per machine that opens with what the machine is and how it was run, and a figure in design.md names the file it comes from. Configure afresh before a run to keep, since CMake reads the commit when it configures.

[`benchmark/static_analysis.py`](benchmark/static_analysis.py) compiles each kernel with GCC 15 and Clang 22 for Haswell, Cascade Lake, Ice Lake and Zen 2 to 4, and with Clang for Neoverse N1, N2 and V2, and writes llvm-mca's analysis of each under [`benchmark/mca/`](benchmark/mca/README.md). It needs the build configured above, for zp7, and noble's `libstdc++-14-dev-arm64-cross` for the AArch64 targets:

```sh
sudo apt-get install libstdc++-14-dev-arm64-cross
python3 benchmark/static_analysis.py --zp7 build-benchmark/_deps/zp7-src
```

Given `--uica` and a [uiCA](https://github.com/andreas-abel/uiCA) checkout that its own `setup.sh` has prepared, the script also has uiCA simulate the same regions of the x86-64 code on the three targets it models, Haswell, Cascade Lake and Ice Lake, under [`benchmark/uica/`](benchmark/uica). llvm-mca reports its model, not the hardware, and its Zen 2 model misses the microcode behind `PEXT` and `PDEP`. A claim about how fast an instruction is cites [uops.info](https://uops.info) by instruction and microarchitecture rather than restating a number.

The [Benchmark workflow](.github/workflows/benchmark.yml) runs both, by hand and on a pull request that touches the kernels or `benchmark/`: the benchmark with GCC 15 and Clang 22 on `ubuntu-24.04` and `ubuntu-24.04-arm` at `-march=native`, `-mcpu=native` on Arm, with each job's page in its summary, and the analysis beside them, uiCA included, pinned by commit, reporting any difference from the checked-in files. A benchmark reports a number and never fails on one, so it is not a required check.

### Succinct benchmark

`bit_select_one` is justified by succinct data structures, so [`benchmark/succinct/`](benchmark/succinct) holds it to that field's practice. `select_dictionary.hpp` is a rank/select dictionary a user of xstd would write: a count per block of eight words, a block sampled every 8192 ones, a binary search between samples, a word scan by `popcount`, and `bit_select_one` within the word. `bench_select` builds it over a bit vector of 2<sup>30</sup> bits, by default, at uniform densities from 1% to 90% and in a clustered distribution, and times 4 million selects of random ranks against [sux](https://github.com/vigna/sux)'s `Rank9Sel` and [SDSL](https://github.com/xxsds/sdsl-lite)'s `select_support_mcl`, each the fastest of five interleaved rounds. A last column replaces `bit_select_one` by one `countr_zero`, so the difference is what the in-word select costs. Every select must agree across the three libraries, and every rank with sux's, or the executable exits 1. CMake fetches both libraries, pinned by commit, and reads them as headers only; they need GCC or Clang:

```sh
cmake -S . -B build-succinct -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DCMAKE_CXX_FLAGS=-march=native -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_SUCCINCT_BENCHMARKS=ON
cmake --build build-succinct
build-succinct/benchmark/succinct/bench_select
```

A run takes five to eight minutes and under 600 MB of memory; a number of bits as its argument runs a smaller vector. [`benchmark/succinct/results.md`](benchmark/succinct/results.md) keeps a run with the machine it names.

## Constant-time checks

"Branch-free" is a claim about control flow, and a constant-time engineer asks a sharper one: does a kernel's time depend on secret data? [`test/constant_time/`](test/constant_time) answers the part of it that control flow and memory addresses decide, per kernel and per secret argument, over the cases in [`cases.hpp`](test/constant_time/cases.hpp), each named `kernel.secret`. `constant_time_memcheck` marks the secret argument undefined and runs the kernel under Valgrind, which then reports every branch and every memory address computed from it, as ctgrind does. A case that should be clean is a test that passes; a case that branches on its secret or indexes memory by it is a test expected to fail, so a change either way breaks the suite.

```sh
sudo apt-get install valgrind
cmake -S . -B build-ct -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DCMAKE_CXX_FLAGS=-march=x86-64-v3 -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_CONSTANT_TIME_TESTS=ON
cmake --build build-ct
ctest --test-dir build-ct --output-on-failure
```

[`test/constant_time/results.md`](test/constant_time/results.md) keeps a run. The [Constant time workflow](.github/workflows/constant-time.yml) runs the tests with GCC 15 and Clang 22, with and without `-march=x86-64-v3`, weekly, by hand, and on a pull request that touches the portable kernels or `test/constant_time/`. It is not a required check, since its path filter would leave it pending on every pull request it does not cover.

## Examples

Each header's reference page shows a short program from `examples/<group>/`, built and run with the tests, as the gate above says. [`examples/perft/`](examples/perft) is a program of its own, behind `XSTD_INTS_BUILD_EXAMPLES`: a chess move generator built on the library as an engine author would use it: `xstd::countr_zero` to walk a bitboard, and the attacks of the sliding pieces found three ways, each its own table, `xstd::bit_compress` indexing a table as Stockfish's BMI2 path does, hyperbola quintessence over `xstd::bit_reverse`, and magic bitboards, which use no xstd function, as the baseline. Perft counts the leaves of the legal move tree, and every count must equal the one chessprogramming.org publishes for the start position, Kiwipete and positions 3 to 6, so a wrong bit primitive anywhere fails it. Every table is also checked against a square-by-square walk before it is used.

```sh
cmake -S . -B build-perft -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DCMAKE_CXX_FLAGS=-march=x86-64-v3 -DBUILD_TESTING=OFF -DXSTD_INTS_BUILD_EXAMPLES=ON
cmake --build build-perft
ctest --test-dir build-perft
build-perft/examples/perft/perft full
```

The test runs the suite to shallow depths in seconds; `perft full` runs it to depths of up to 194 million leaves and prints each method's speed. [`examples/perft/results.md`](examples/perft/results.md) keeps a run. The [Perft workflow](.github/workflows/perft.yml) runs `perft full` with the portable kernels and at `-march=x86-64-v3` on `ubuntu-24.04`, and on `ubuntu-24.04-arm`, weekly, by hand, and on a pull request that touches the bit functions or the example. It is not a required check, since its path filter would leave it pending on every pull request it does not cover.

## Standards-paper tracking

Implementation-relevant proposals must record the paper number, the revision-pinned wording reviewed by xstd, the corresponding live `cplusplus/papers` tracking issue, the last-reviewed date, and a short statement saying whether xstd implements, partially follows, extends, or merely references the paper. Unversioned `wg21.link/P####` links are reserved for links explicitly described as the latest revision; implementation and conformance claims use pinned `P####R#` links. Durable prose does not copy volatile WG21 status labels.

A new paper revision or a change on its tracking issue triggers a review, not an automatic code change. Update the review date only after inspecting the relevant revision and reconsidering xstd's stated relationship.

The table records reviews; the [Upstream watch workflow](.github/workflows/upstream-watch.yml) records changes. Every Monday it runs [`tools/upstream_watch.py`](tools/upstream_watch.py), which compares upstream with what was last reviewed and opens or updates one issue, "Upstream changes to review", naming each difference:

- a paper revision on wg21.link newer than its row's, or a change of state, labels or milestone on its tracking issue;
- a change to `[bit]`, `[bitmask.types]`, `[charconv.to.chars]` or `[iterator.concept.winc]` in [cplusplus/draft](https://github.com/cplusplus/draft) since the reviewed commit, shown as a diff of the clause;
- a value of `__cpp_lib_bitops` in libstdc++ or libc++ trunk other than the reviewed one, with the forwarding overloads it makes live, read from the thresholds in `include/xstd/ints/bit/detail/std_*.hpp`, and the tests that then exercise them;
- an LWG issue against those clauses that is new, or whose status has changed.

Everything but the table's revisions is recorded in [`tools/upstream-watch.json`](tools/upstream-watch.json). After a review, update the paper's row by hand, run `tools/upstream_watch.py --record` with a `GITHUB_TOKEN` for the rest, and close the issue. `tools/upstream_watch.py` alone prints the report without touching anything, and `python3 -m unittest tools/test_upstream_watch.py` checks it offline against a seeded change.

| Paper | Reviewed wording | Tracking issue | Last reviewed | Relationship |
|---|---|---|---|---|
| [P3104R6](https://github.com/cplusplus/papers/issues/1768) | [P3104R6](https://wg21.link/P3104R6) | [cplusplus/papers#1768](https://github.com/cplusplus/papers/issues/1768) | 2026-10-10 | Supplies `bit_reverse`, `bit_repeat`, `bit_compress` and `bit_expand`. xstd implements the wording, R5's plus R6's constant-evaluation remark on `bit_repeat`, forwards to `<bit>` once `__cpp_lib_bitops` reaches `202607L`, except `bit_compress` and `bit_expand` on libstdc++ with fast BMI2, whose `<bit>` emits no `PEXT` or `PDEP`, and extends the domain to every xstd unsigned integer. |
| [P3793R2](https://github.com/cplusplus/papers/issues/2399) | [P3793R2](https://wg21.link/P3793R2) | [cplusplus/papers#2399](https://github.com/cplusplus/papers/issues/2399) | 2026-10-17 | Supplies `shl` and `shr`. xstd implements the wording, forwards to `<bit>` once `__cpp_lib_bitops` reaches `202606L`, and extends the domain to every pair of xstd integers, a count of any `integer` type included. |
| [P3666R5](https://github.com/cplusplus/papers/issues/2420) | [P3666R5](https://wg21.link/P3666R5) | [cplusplus/papers#2420](https://github.com/cplusplus/papers/issues/2420) | 2026-10-24 | Makes `_BitInt(N)` and `unsigned _BitInt(N)` signed and unsigned integer types that are integral, paired by `make_signed` and `make_unsigned`, with `numeric_limits`, and exempt from integral promotion, as xstd's concepts, traits and `promoted_t` already treat Clang's. Against LEWG's earlier polls, R5 standardizes the support libc++ already ships, `<bit>`, `to_chars` and `from_chars` among it, asks for `to_chars` and `from_chars` at every width where libc++ stops at 128 bits, and adds an `abs` that returns `T`. xstd forwards `<bit>` and `to_chars` wherever the standard library takes the call, and its `abs` already returns `T` for a `_BitInt`; its own kernels serve a library that refuses `_BitInt`, as libstdc++ does, and `to_chars` past libc++'s 128 bits. R5 keeps R4's drop of the `bit_int` and `bit_uint` aliases, which xstd keeps as its own, and R4's `[iterator.concept.winc]` change, which asks an integer-class type to be wider than the standard integer types only, so `int128` and `uint128` stay integer-class beside `_BitInt(128)`. |
| [P3701R0](https://github.com/cplusplus/papers/issues/2330) | [P3701R0](https://wg21.link/P3701R0) | [cplusplus/papers#2330](https://github.com/cplusplus/papers/issues/2330) | 2026-08-18 | Supplies arithmetic-integer vocabulary and the built-in type boundary. xstd additionally admits paired integer-class types, requires valid signed/unsigned transformations, and is cv-transparent where the paper excludes cv-qualified types. |
| [P3724R4](https://github.com/cplusplus/papers/issues/2354) | [P3724R4](https://wg21.link/P3724R4) | [cplusplus/papers#2354](https://github.com/cplusplus/papers/issues/2354) | 2026-08-18 | Supplies division-result vocabulary and relevant rounding semantics. xstd intentionally supports only truncating, Euclidean, and floored quotient/remainder operations over its broader integer domain. |

## Required status checks

The names to tick under branch protection, exactly as GitHub reports them:

| Check | Covers |
| :--- | :--- |
| `actionlint / actionlint` | workflow syntax |
| `audit / audit` | the stubs render from [`.github/cpp-ci.toml`](.github/cpp-ci.toml), include comments name what is used, `ranges::` is qualified, and the headers are layered against [`tools/layering.toml`](tools/layering.toml) |
| `android / all` | NDK r30 at API 35, 36 and 37 |
| `apple_clang / all` | Xcode 16.4 and 26.6, Debug and Release |
| `clang / all` | Clang 22, 23, 24-SVN with libstdc++ |
| `clang_cl / all` | clang-cl on VS 2022, 2026, 2026-Preview |
| `clang_format / clang-format` | `clang-format --dry-run --Werror` against [`.clang-format`](.clang-format) |
| `clang_libcxx / all` | Clang 22, 23, 24-SVN with libc++ |
| `clang_tidy / all` | clang-tidy on all three rungs |
| `codegen / all` | GCC 15 and Clang 22 assembly on x86-64 and AArch64 |
| `codeql / Analyze` | `security-extended` |
| `consumption / Consume` | the three CMake consumption models |
| `coverage / gcovr` | 100% of lines and branches |
| `gcc / all` | GCC 15, 16, 17-SVN |
| `ios / all` | the iOS Simulator at iOS 18, 26 and 27 |
| `mingw / all` | MinGW 15 and 16 |
| `msvc / all` | cl on VS 2022, 2026 and 2026-Preview |
| `msvc_analyze / all` | `/analyze` on the same three rungs |
| `pages / site` | `mkdocs build --strict`: every page and anchor a link names exists |
| `s390x / all` | GCC 15's s390x cross compiler under QEMU |
| `sanitizers / all` | all fifteen sanitizer legs |
| `wasm32 / all` | Emscripten 6.0.12 under node |

Each ladder ends in an `all` job that is red unless every one of its legs succeeded, and that gate is what
branch protection requires: a leg name changes whenever a rung moves, the gate name does not.

Codecov posts two more, `codecov/project` and `codecov/patch`, which carry the same 100% bar for the whole
tree and for the diff.

The [Scorecard workflow](.github/workflows/scorecard.yml) cannot be required: it runs on pushes to `main` and
on a schedule, never on a pull request.

The gate is this repository's own job, carrying the required name, beside the shared ladder it waits for. On a
pull request, [`changes.yml`](.github/workflows/changes.yml) first compares the diff with the paths no ladder
builds: prose, `doc/`, the suites with workflows of their own (`benchmark/`,
`test/codegen/`, `test/constant_time/`, `test/exhaustive/`, `test/fuzz/`, `test/mutation/`, `test/proofs/`), `tools/`, `mkdocs.yml`, the manifest, and the workflows that are not
ladders. The README counts as prose unless one of its ```` ```cpp ```` blocks, each compiled as a test, is added,
removed or changed. When every changed file is one of those, the ladder is skipped and its gate passes; any other
file, a new directory included, runs the ladder, reduced for a compiler ladder as above, and the gate passes only if
every leg did. Any other event, a manual run and the canary's weekly dispatch among them, always builds. The names
under branch protection do not change.

## Releases

A release is a tag `vX.Y.Z` matching `project(VERSION)`. Before the tag, [CHANGELOG.md](CHANGELOG.md) has the release's entry, written from the pull requests merged since the previous tag and grouped by what a user meets, with its date in place of "unreleased". Consumers fetch a release by its tag, through CMake's FetchContent or a commit pin; the library goes to no package registry.

## License

By contributing, you agree that your contributions will be licensed under the [Boost Software License, Version 1.0](LICENSE_1_0.txt), the same license that covers the rest of this repository.
