vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO rhalbersma/xstd-ints
    REF "v${VERSION}"
    SHA512 a98c6cc3eb60c51da383f091b8bcc51d4f166e8eecf2d76d0ee0c896f1a9eef6a59ea5f00ce9cba6b73821fc2c40a7970fa449c7e36b5c116e86a31984e9b366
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
