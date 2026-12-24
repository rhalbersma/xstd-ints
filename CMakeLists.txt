#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    xstd-ints
    VERSION 0.6.0
    DESCRIPTION "Integer extensions to the C++ Standard Library"
    # Spelled out rather than derived from ${PROJECT_NAME}: project() expands its
    # own arguments before it sets that variable, so a derived URL would silently
    # record https://github.com/rhalbersma/ with no repository on the end.
    HOMEPAGE_URL "https://github.com/rhalbersma/xstd-ints"
    LANGUAGES CXX
)

include(GNUInstallDirs)

# The strictly conforming dialect, for the library and anything a consumer builds
# against it. Set before any target; consumers keep control over their own. The test
# matrix relaxes it below, and only there.
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    ${PROJECT_NAME} INTERFACE
)

# Consumed as xstd::ints, following Boost: the package keeps the repository's name
# (find_package(xstd-ints)) while the target is a component of one umbrella namespace,
# so xstd::ints sits beside xstd::bits the way Boost::mp11 sits beside Boost::hash2.
# EXPORT_NAME is what lets the exported name differ from the target name; the alias
# below must spell the same thing, or an add_subdirectory consumer and a find_package
# consumer would end up with two different names for one library.
set_target_properties(${PROJECT_NAME} PROPERTIES EXPORT_NAME ints)
add_library(xstd::ints ALIAS ${PROJECT_NAME})

# No target_include_directories: the HEADERS file set below adds its base
# directory, and install(TARGETS ... FILE_SET) adds the install destination.
target_compile_features(
    ${PROJECT_NAME} INTERFACE
    cxx_std_23
)

target_sources(
    ${PROJECT_NAME} INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
        include/xstd/ints.hpp
        include/xstd/ints/bit.hpp
        include/xstd/ints/bit/bit_ceil.hpp
        include/xstd/ints/bit/bit_compress.hpp
        include/xstd/ints/bit/bit_expand.hpp
        include/xstd/ints/bit/bit_floor.hpp
        include/xstd/ints/bit/bit_isolate_lowest_one.hpp
        include/xstd/ints/bit/bit_rank_one.hpp
        include/xstd/ints/bit/bit_rank_zero.hpp
        include/xstd/ints/bit/bit_repeat.hpp
        include/xstd/ints/bit/bit_reset_lowest_one.hpp
        include/xstd/ints/bit/bit_reverse.hpp
        include/xstd/ints/bit/bit_select_one.hpp
        include/xstd/ints/bit/bit_select_result.hpp
        include/xstd/ints/bit/bit_select_zero.hpp
        include/xstd/ints/bit/bit_width.hpp
        include/xstd/ints/bit/byteswap.hpp
        include/xstd/ints/bit/countl_one.hpp
        include/xstd/ints/bit/countl_zero.hpp
        include/xstd/ints/bit/countr_one.hpp
        include/xstd/ints/bit/countr_zero.hpp
        include/xstd/ints/bit/detail/bit_ceil.hpp
        include/xstd/ints/bit/detail/bit_compress.hpp
        include/xstd/ints/bit/detail/bit_expand.hpp
        include/xstd/ints/bit/detail/bit_floor.hpp
        include/xstd/ints/bit/detail/bit_isolate_lowest_one.hpp
        include/xstd/ints/bit/detail/bit_rank_one.hpp
        include/xstd/ints/bit/detail/bit_rank_zero.hpp
        include/xstd/ints/bit/detail/bit_repeat.hpp
        include/xstd/ints/bit/detail/bit_reset_lowest_one.hpp
        include/xstd/ints/bit/detail/bit_reverse.hpp
        include/xstd/ints/bit/detail/bit_select_one.hpp
        include/xstd/ints/bit/detail/bit_select_result.hpp
        include/xstd/ints/bit/detail/bit_select_zero.hpp
        include/xstd/ints/bit/detail/bit_width.hpp
        include/xstd/ints/bit/detail/block_width.hpp
        include/xstd/ints/bit/detail/byteswap.hpp
        include/xstd/ints/bit/detail/compress.hpp
        include/xstd/ints/bit/detail/countl_one.hpp
        include/xstd/ints/bit/detail/countl_zero.hpp
        include/xstd/ints/bit/detail/countr_one.hpp
        include/xstd/ints/bit/detail/countr_zero.hpp
        include/xstd/ints/bit/detail/expand.hpp
        include/xstd/ints/bit/detail/has_single_bit.hpp
        include/xstd/ints/bit/detail/intrinsic/bmi2.hpp
        include/xstd/ints/bit/detail/intrinsic/compress.hpp
        include/xstd/ints/bit/detail/intrinsic/expand.hpp
        include/xstd/ints/bit/detail/intrinsic/gfni.hpp
        include/xstd/ints/bit/detail/intrinsic/rbit.hpp
        include/xstd/ints/bit/detail/intrinsic/reverse.hpp
        include/xstd/ints/bit/detail/intrinsic/select_one.hpp
        include/xstd/ints/bit/detail/intrinsic/select_zero.hpp
        include/xstd/ints/bit/detail/low_bits.hpp
        include/xstd/ints/bit/detail/mirror_blocks.hpp
        include/xstd/ints/bit/detail/popcount.hpp
        include/xstd/ints/bit/detail/portable/compress.hpp
        include/xstd/ints/bit/detail/portable/expand.hpp
        include/xstd/ints/bit/detail/portable/reverse.hpp
        include/xstd/ints/bit/detail/portable/select_one.hpp
        include/xstd/ints/bit/detail/portable/select_zero.hpp
        include/xstd/ints/bit/detail/reverse.hpp
        include/xstd/ints/bit/detail/rotl.hpp
        include/xstd/ints/bit/detail/rotr.hpp
        include/xstd/ints/bit/detail/select_one.hpp
        include/xstd/ints/bit/detail/select_zero.hpp
        include/xstd/ints/bit/detail/shift.hpp
        include/xstd/ints/bit/detail/shift_count.hpp
        include/xstd/ints/bit/detail/shl.hpp
        include/xstd/ints/bit/detail/shr.hpp
        include/xstd/ints/bit/detail/std_permutes_bits.hpp
        include/xstd/ints/bit/detail/std_rotates.hpp
        include/xstd/ints/bit/detail/std_shifts.hpp
        include/xstd/ints/bit/detail/std_swaps_bytes.hpp
        include/xstd/ints/bit/has_single_bit.hpp
        include/xstd/ints/bit/popcount.hpp
        include/xstd/ints/bit/ranges.hpp
        include/xstd/ints/bit/ranges/bit_ceil.hpp
        include/xstd/ints/bit/ranges/bit_compress.hpp
        include/xstd/ints/bit/ranges/bit_expand.hpp
        include/xstd/ints/bit/ranges/bit_floor.hpp
        include/xstd/ints/bit/ranges/bit_isolate_lowest_one.hpp
        include/xstd/ints/bit/ranges/bit_rank_one.hpp
        include/xstd/ints/bit/ranges/bit_rank_zero.hpp
        include/xstd/ints/bit/ranges/bit_repeat.hpp
        include/xstd/ints/bit/ranges/bit_reset_lowest_one.hpp
        include/xstd/ints/bit/ranges/bit_reverse.hpp
        include/xstd/ints/bit/ranges/bit_select_one.hpp
        include/xstd/ints/bit/ranges/bit_select_zero.hpp
        include/xstd/ints/bit/ranges/bit_width.hpp
        include/xstd/ints/bit/ranges/byteswap.hpp
        include/xstd/ints/bit/ranges/countl_one.hpp
        include/xstd/ints/bit/ranges/countl_zero.hpp
        include/xstd/ints/bit/ranges/countr_one.hpp
        include/xstd/ints/bit/ranges/countr_zero.hpp
        include/xstd/ints/bit/ranges/detail/block_output_range.hpp
        include/xstd/ints/bit/ranges/detail/block_range.hpp
        include/xstd/ints/bit/ranges/detail/countl_zero.hpp
        include/xstd/ints/bit/ranges/detail/countr_zero.hpp
        include/xstd/ints/bit/ranges/detail/popcount.hpp
        include/xstd/ints/bit/ranges/detail/shift.hpp
        include/xstd/ints/bit/ranges/detail/skip_blocks.hpp
        include/xstd/ints/bit/ranges/has_single_bit.hpp
        include/xstd/ints/bit/ranges/popcount.hpp
        include/xstd/ints/bit/ranges/rotl.hpp
        include/xstd/ints/bit/ranges/rotr.hpp
        include/xstd/ints/bit/ranges/shl.hpp
        include/xstd/ints/bit/ranges/shr.hpp
        include/xstd/ints/bit/rotl.hpp
        include/xstd/ints/bit/rotr.hpp
        include/xstd/ints/bit/shl.hpp
        include/xstd/ints/bit/shr.hpp
        include/xstd/ints/charconv.hpp
        include/xstd/ints/charconv/to_chars.hpp
        include/xstd/ints/concepts.hpp
        include/xstd/ints/concepts/alignable.hpp
        include/xstd/ints/concepts/bit_mask.hpp
        include/xstd/ints/concepts/block_range.hpp
        include/xstd/ints/concepts/detail/signed_integer.hpp
        include/xstd/ints/concepts/integer.hpp
        include/xstd/ints/concepts/integer_class.hpp
        include/xstd/ints/concepts/nothrow_const_operators.hpp
        include/xstd/ints/concepts/signed_integer.hpp
        include/xstd/ints/concepts/unsigned_integer.hpp
        include/xstd/ints/cstdint.hpp
        include/xstd/ints/cstdint/bit_int.hpp
        include/xstd/ints/cstdint/int128.hpp
        include/xstd/ints/cstdlib.hpp
        include/xstd/ints/cstdlib/abs.hpp
        include/xstd/ints/cstdlib/div.hpp
        include/xstd/ints/cstdlib/div_ceil.hpp
        include/xstd/ints/cstdlib/div_euclid.hpp
        include/xstd/ints/cstdlib/div_floor.hpp
        include/xstd/ints/cstdlib/div_result.hpp
        include/xstd/ints/cstdlib/sign.hpp
        include/xstd/ints/cstdlib/uabs.hpp
        include/xstd/ints/detail/alignable.hpp
        include/xstd/ints/detail/bit_int.hpp
        include/xstd/ints/detail/block_range.hpp
        include/xstd/ints/detail/delegates_to_std.hpp
        include/xstd/ints/detail/digits10.hpp
        include/xstd/ints/detail/div.hpp
        include/xstd/ints/detail/div_result.hpp
        include/xstd/ints/detail/int128.hpp
        include/xstd/ints/detail/integer.hpp
        include/xstd/ints/detail/integer_class.hpp
        include/xstd/ints/detail/is_signed.hpp
        include/xstd/ints/detail/is_unsigned.hpp
        include/xstd/ints/detail/make_signed.hpp
        include/xstd/ints/detail/make_unsigned.hpp
        include/xstd/ints/detail/nothrow_const_operators.hpp
        include/xstd/ints/detail/numeric_limits.hpp
        include/xstd/ints/detail/promoted.hpp
        include/xstd/ints/detail/sign.hpp
        include/xstd/ints/detail/std_writes_chars.hpp
        include/xstd/ints/detail/to_chars.hpp
        include/xstd/ints/detail/uabs.hpp
        include/xstd/ints/detail/unsigned_integer.hpp
        include/xstd/ints/ext/absl.hpp
        include/xstd/ints/ext/absl/int128.hpp
        include/xstd/ints/ext/boost.hpp
        include/xstd/ints/ext/boost/hash2.hpp
        include/xstd/ints/ext/boost/int128.hpp
        include/xstd/ints/format.hpp
        include/xstd/ints/format/detail/decimal.hpp
        include/xstd/ints/format/div_result.hpp
        include/xstd/ints/limits.hpp
        include/xstd/ints/limits/numeric_limits.hpp
        include/xstd/ints/memory.hpp
        include/xstd/ints/memory/align_down.hpp
        include/xstd/ints/memory/align_up.hpp
        include/xstd/ints/memory/is_aligned.hpp
        include/xstd/ints/type_traits.hpp
        include/xstd/ints/type_traits/is_signed.hpp
        include/xstd/ints/type_traits/is_unsigned.hpp
        include/xstd/ints/type_traits/make_signed.hpp
        include/xstd/ints/type_traits/make_unsigned.hpp
        include/xstd/ints/type_traits/promoted.hpp
)

# Every header under include/ must be in the file set above, which is all an install copies: a header left out is
# one an installed consumer's #include cannot find, while every leg building from the source tree still finds it.
get_target_property(declared_headers ${PROJECT_NAME} HEADER_SET)
file(
    GLOB_RECURSE headers_on_disk
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
)

set(undeclared_headers)
foreach(h ${headers_on_disk})
    if(NOT h IN_LIST declared_headers)
        file(RELATIVE_PATH undeclared ${CMAKE_CURRENT_SOURCE_DIR} ${h})
        list(APPEND undeclared_headers ${undeclared})
    endif()
endforeach()

if(undeclared_headers)
    list(SORT undeclared_headers)
    string(REPLACE ";" "\n  " undeclared_header_lines "${undeclared_headers}")
    message(FATAL_ERROR
        "These headers exist under include/ but are not in the HEADERS file set above, so they would not "
        "be installed:\n  ${undeclared_header_lines}\nAdd them there, or delete them."
    )
endif()

# Tests and their Boost.Test dependency only exist when xstd-ints is being
# developed; a consumer vendoring this directory gets the header-only target.
if(PROJECT_IS_TOP_LEVEL)
    string(MAKE_C_IDENTIFIER ${PROJECT_NAME} project_id)
    string(TOUPPER ${project_id} project_option_prefix)

    # What the repository builds for itself stays as strictly conforming as the library, except
    # where strict mode would drop the 128-bit column: <bit>'s functions take std::unsigned_integral,
    # and libstdc++ before 16 carries unsigned __int128 into that concept only outside
    # __STRICT_ANSI__, where libc++ and libstdc++ 16 always do. Dropped, xstd::uint128 would fall
    # out of the bit/ instantiation lists rather than fail, the worse of the two outcomes. The
    # question is put to the toolchain rather than to a version number, so a clang on libstdc++ 15
    # gets that library's answer, and MSVC and 32-bit targets, with no unsigned __int128 to lose,
    # stay strict. The standard is named because nothing sets CMAKE_CXX_STANDARD, and GCC's and
    # Clang's default dialects are gnu ones, where the question cannot be asked.
    try_compile(
        ${project_option_prefix}_STRICT_DROPS_UINT128
        SOURCE_FROM_CONTENT strict_drops_uint128.cpp [[
            #include <concepts>
            #if !defined(__SIZEOF_INT128__) || defined(_MSC_VER)
            #error "no unsigned __int128 to lose"
            #endif
            static_assert(not std::unsigned_integral<unsigned __int128>);
            auto main() -> int { return 0; }
        ]]
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    if(${project_option_prefix}_STRICT_DROPS_UINT128)
        message(STATUS "Tests, fuzz targets and mutants compile as gnu++: strict mode drops unsigned __int128 from std::unsigned_integral here")
    else()
        message(STATUS "Tests, fuzz targets and mutants compile as strictly as the library")
    endif()

    include(CTest)
    if(BUILD_TESTING)
        # The library's own dialect above is untouched; only the tests relax, and only where asked.
        set(CMAKE_CXX_EXTENSIONS ${${project_option_prefix}_STRICT_DROPS_UINT128})

        add_subdirectory(test)
    endif()

    # Off by default, and outside BUILD_TESTING: ClusterFuzzLite builds the fuzz targets
    # alone, without the test tree's Boost.Test. Clang only, libFuzzer being clang's.
    option(${project_option_prefix}_BUILD_FUZZERS "Build the libFuzzer targets under test/fuzz/" OFF)

    if(${project_option_prefix}_BUILD_FUZZERS)
        add_subdirectory(test/fuzz)
    endif()

    # Off by default, and outside BUILD_TESTING: the codegen tests compile to assembly and read it with FileCheck, so
    # they need neither Boost.Test nor a test executable. enable_testing() stays here, where ctest looks for the tests.
    option(${project_option_prefix}_BUILD_CODEGEN_TESTS "Check the assembly the bit kernels compile to, under test/codegen/" OFF)

    if(${project_option_prefix}_BUILD_CODEGEN_TESTS)
        enable_testing()
        add_subdirectory(test/codegen)
    endif()

    # Off by default, and outside BUILD_TESTING: each exhaustive sweep runs for minutes and needs no Boost.Test, so it
    # is a job of its own rather than a unit test. enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_EXHAUSTIVE_TESTS "Build the exhaustive 16-bit sweeps under test/exhaustive/" OFF)

    if(${project_option_prefix}_BUILD_EXHAUSTIVE_TESTS)
        enable_testing()
        add_subdirectory(test/exhaustive)
    endif()

    # Off by default, and outside BUILD_TESTING: the proofs run Z3 from Python for many minutes and need no Boost.Test.
    # enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_PROOFS "Prove the portable bit kernels with Z3, under test/proofs/" OFF)

    if(${project_option_prefix}_BUILD_PROOFS)
        enable_testing()
        add_subdirectory(test/proofs)
    endif()

    # Off by default, and outside BUILD_TESTING: Mull's clang plugin builds its own copy of the unit tests, unoptimized and
    # instrumented, and the run takes minutes. enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_MUTATION_TESTS "Score the unit tests by the mutants they kill, under test/mutation/" OFF)

    if(${project_option_prefix}_BUILD_MUTATION_TESTS)
        enable_testing()
        add_subdirectory(test/mutation)
    endif()

    # Off by default, and outside BUILD_TESTING: a benchmark reports what a machine does rather than passing or failing,
    # so it is an executable to run by hand, not a test, and it fetches nanobench, which nothing else needs.
    option(${project_option_prefix}_BUILD_BENCHMARKS "Build the bit-kernel benchmarks under benchmark/" OFF)

    if(${project_option_prefix}_BUILD_BENCHMARKS)
        add_subdirectory(benchmark)
    endif()

    # Off by default, and outside BUILD_TESTING: the constant-time checks run the kernels under Valgrind, which nothing
    # else needs. enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_CONSTANT_TIME_TESTS "Check the portable bit kernels for secret-dependent branches and addresses, under test/constant_time/" OFF)

    if(${project_option_prefix}_BUILD_CONSTANT_TIME_TESTS)
        enable_testing()
        add_subdirectory(test/constant_time)
    endif()

    # Off by default, and outside BUILD_TESTING: the standard libraries' own test suites, fetched at the tags the stable
    # rungs pin and rewritten onto xstd's functions. enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_STD_TEST_SUITES "Run the standard libraries' tests of what xstd mirrors, under test/std-test-suite/" OFF)

    if(${project_option_prefix}_BUILD_STD_TEST_SUITES)
        enable_testing()
        add_subdirectory(test/std-test-suite)
    endif()

    # Off by default, and outside BUILD_TESTING: the examples are programs that use the library the way its users do,
    # each checking its own output. enable_testing() stays here for the reason given above.
    option(${project_option_prefix}_BUILD_EXAMPLES "Build the example programs under examples/" OFF)

    if(${project_option_prefix}_BUILD_EXAMPLES)
        enable_testing()
        add_subdirectory(examples/perft)
    endif()

    # Off by default, and outside BUILD_TESTING: it builds a dictionary over a billion bits to time against sux and SDSL,
    # whose headers need GCC or Clang, and reports what a machine does rather than passing or failing.
    option(${project_option_prefix}_BUILD_SUCCINCT_BENCHMARKS "Build the select benchmark against sux and SDSL under benchmark/succinct/" OFF)

    if(${project_option_prefix}_BUILD_SUCCINCT_BENCHMARKS)
        add_subdirectory(benchmark/succinct)
    endif()
endif()

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    FILE_SET HEADERS
)
install(
    EXPORT ${PROJECT_NAME}Targets
    NAMESPACE xstd::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# So consumers can find_package(xstd-ints CONFIG). ARCH_INDEPENDENT because a
# header-only library has no architecture-specific binaries.
include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
