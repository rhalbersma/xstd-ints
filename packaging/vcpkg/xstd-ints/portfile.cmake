vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO rhalbersma/xstd-ints
    REF "v${VERSION}"
    SHA512 edee8c9cbde4842679ace0ce3f9492b5801eeea64c374a778ffab1c30ed9f106572edb2a193b8250b3de41c6db367ed739bf2b8013f410eefb0bffaabd79beb5
    HEAD_REF main
)

set(VCPKG_BUILD_TYPE release) # header-only

vcpkg_cmake_configure(
    SOURCE_PATH "${SOURCE_PATH}"
    OPTIONS
        -DBUILD_TESTING=OFF
)
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(CONFIG_PATH lib/cmake/${PORT})

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/lib")

file(INSTALL "${CMAKE_CURRENT_LIST_DIR}/usage" DESTINATION "${CURRENT_PACKAGES_DIR}/share/${PORT}")
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE_1_0.txt")
