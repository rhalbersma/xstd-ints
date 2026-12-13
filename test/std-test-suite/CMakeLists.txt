#          Copyright Rein Halbersma 2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# The dialect the suites' markers are read against: the library's own C++23, or a -std= that names one, GNU mode and all.
if(CMAKE_CXX_FLAGS MATCHES "-std=gnu")
    set(CMAKE_CXX_EXTENSIONS ON)
elseif(NOT CMAKE_CXX_FLAGS MATCHES "-std=")
    set(CMAKE_CXX_STANDARD 23)
endif()

# No suite test is a module, and a test of diagnostics builds under -verify, which fails a dependency scan given its flags.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# cpp-ci at the commit the workflows pin, so each suite's tag is the one its stable rung builds with.
file(STRINGS "${PROJECT_SOURCE_DIR}/.github/cpp-ci.toml" cpp_ci_pin REGEX "^pin = \"[0-9a-f]+\"" LIMIT_COUNT 1)
if(NOT cpp_ci_pin MATCHES "\"([0-9a-f]+)\"")
    message(FATAL_ERROR "no cpp-ci pin in .github/cpp-ci.toml")
endif()

include(FetchContent)
FetchContent_Declare(
    cpp-ci
    GIT_REPOSITORY https://github.com/rhalbersma/cpp-ci.git
    GIT_TAG ${CMAKE_MATCH_1}
)
FetchContent_MakeAvailable(cpp-ci)
include(${cpp-ci_SOURCE_DIR}/cmake/StdTestSuite.cmake)

# The 128-bit class types the tests also run over, beside the bit-precise widths include/xstd_types.hpp names.
include(${PROJECT_SOURCE_DIR}/test/cmake/int128.cmake)
if(NOT ${project_id}_test_boost_int128 OR NOT ${project_id}_test_absl_int128)
    message(FATAL_ERROR "The standard library test suites run over Boost.Int128's and Abseil's 128-bit types; find or fetch both")
endif()

add_library(${project_id}_std_test_suite_types INTERFACE)
target_include_directories(${project_id}_std_test_suite_types INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${project_id}_std_test_suite_types INTERFACE xstd::ints ${${project_id}_test_boost_int128} ${${project_id}_test_absl_int128})

# Each suite against the standard library it is written for: libc++'s tests reach libc++'s own extensions, and
# libstdc++'s support headers include its internal ones.
include(CheckCXXSymbolExists)
check_cxx_symbol_exists(_LIBCPP_VERSION version ${project_id}_std_test_suite_libcpp)
# The development rung reads GCC trunk's tests of what only trunk has, which are C++29's: -std=gnu++2d in the flags.
set(${project_option_prefix}_STD_TEST_SUITE_RUNG stable CACHE STRING "The cpp-ci rung whose pinned suite runs: stable, or development")
set(rung ${${project_option_prefix}_STD_TEST_SUITE_RUNG})
if(MSVC)
    # The MSVC STL's tests alone, on the library they are written for; neither of the others builds against it.
elseif(${project_id}_std_test_suite_libcpp)
    std_test_suite(libcxx MAPPING libcxx.toml LINK_LIBRARIES ${project_id}_std_test_suite_types RUNG ${rung})
elseif(rung STREQUAL "development")
    std_test_suite(libstdcxx MAPPING libstdcxx-trunk.toml LINK_LIBRARIES ${project_id}_std_test_suite_types RUNG ${rung})
else()
    std_test_suite(libstdcxx MAPPING libstdcxx.toml LINK_LIBRARIES ${project_id}_std_test_suite_types RUNG ${rung})
endif()

# The MSVC STL's tests need none of its internals, so they run beside either suite; cpp-ci pins them on the stable rung.
if(rung STREQUAL "stable")
    std_test_suite(msvc-stl MAPPING msvc-stl.toml LINK_LIBRARIES ${project_id}_std_test_suite_types RUNG ${rung})
endif()
