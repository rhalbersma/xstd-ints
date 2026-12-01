vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO rhalbersma/xstd-ints
    REF "v${VERSION}"
    SHA512 64cdbf503e11f73865bcc8d324cd13316cd72de2b288e90e700ab1b4588141b96f2f4e12f6a1a079059118e7eafa89be1c484174ee4163ecf50d97f4c32eb7a5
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
