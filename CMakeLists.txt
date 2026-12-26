cmake_minimum_required(VERSION 3.20)

project(cylph
    VERSION 0.1.0
    DESCRIPTION "A NumPy-like library for C"
    LANGUAGES C
)

# --- Language standard --------------------------------------------------------

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Options ------------------------------------------------------------------
# Off by default when Cylph is included in another project.
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(CYLPH_IS_MAIN_PROJECT ON)
else()
    set(CYLPH_IS_MAIN_PROJECT OFF)
endif()

option(CYLPH_BUILD_TESTS "Build the Cylph tests and examples" ${CYLPH_IS_MAIN_PROJECT})

# --- Library target -----------------------------------------------------------
# Sources are added by each module via target_sources() in src/<module>/CMakeLists.txt.
add_library(cylph)
add_library(cylph::cylph ALIAS cylph)

target_include_directories(cylph PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# --- Tests --------------------------------------------------------------------
if(CYLPH_BUILD_TESTS)
    include(CTest)
    enable_testing()

    # Unity test framework (simple, header-only style, zero system deps).
    include(FetchContent)

    # SOURCE_SUBDIR names a missing folder on purpose: Unity is only downloaded
    # here, then added below with EXCLUDE_FROM_ALL so it is not installed
    # together with Cylph.
    FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG        v2.6.0
        SOURCE_SUBDIR  download-only
    )
    FetchContent_MakeAvailable(unity)
    add_subdirectory(${unity_SOURCE_DIR} ${unity_BINARY_DIR} EXCLUDE_FROM_ALL)

    # Cylph works with doubles: enable Unity's TEST_ASSERT_EQUAL_DOUBLE family
    # (disabled by default in Unity).
    target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)
endif()

# --- Modules ------------------------------------------------------------------
add_subdirectory(src/core)
add_subdirectory(src/matrix)
add_subdirectory(src/array)
add_subdirectory(src/ops)

# --- Examples -----------------------------------------------------------------
if(CYLPH_BUILD_TESTS)
    add_subdirectory(examples)
endif()

# --- Installation -------------------------------------------------------------
# Lets other projects use find_package(cylph).
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS cylph EXPORT cylph-targets)
install(FILES include/cylph.h DESTINATION include)
install(FILES LICENSE README.md DESTINATION ${CMAKE_INSTALL_DOCDIR})

install(EXPORT cylph-targets
    FILE cylph-config.cmake
    NAMESPACE cylph::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cylph
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/cylph-config-version.cmake
    COMPATIBILITY SameMinorVersion
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/cylph-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cylph
)

# --- Release archives ---------------------------------------------------------
# "cpack" creates cylph-<version>-<system>.zip on Windows, .tar.gz elsewhere.
if(CYLPH_IS_MAIN_PROJECT)
    set(CPACK_PACKAGE_VENDOR "Cylph contributors")
    set(CPACK_PACKAGE_FILE_NAME "cylph-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}")
    if(WIN32)
        set(CPACK_GENERATOR ZIP)
    else()
        set(CPACK_GENERATOR TGZ)
    endif()
    include(CPack)
endif()
