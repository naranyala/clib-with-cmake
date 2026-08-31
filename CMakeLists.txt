# =============================================================================
# Root CMakeLists.txt — showcases advanced CMake features
# =============================================================================
cmake_minimum_required(VERSION 3.14)
project(clib
    VERSION 2.0.0
    DESCRIPTION "C library collection — CMake build system showcase"
    LANGUAGES C
)

# ---------------------------------------------------------------------------
# 1. C standard settings
# ---------------------------------------------------------------------------
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# 2. Build options (cmake -DCLIB_BUILD_XXX=ON/OFF)
# ---------------------------------------------------------------------------
option(BUILD_SHARED_LIBS  "Build shared libraries instead of static" OFF)
option(CLIB_BUILD_EXAMPLES "Build example programs"                 ON)
option(CLIB_BUILD_TESTS    "Build tests"                            ON)
option(CLIB_ENABLE_LOG     "Enable logging library"                 ON)
option(CLIB_ENABLE_JSON    "Enable JSON library (needs FetchContent)" ON)
option(CLIB_ENABLE_PLUGIN  "Enable plugin library (needs dlopen)"   ON)

# ---------------------------------------------------------------------------
# 3. Compiler flags via add_compile_options + generator expressions
# ---------------------------------------------------------------------------
add_compile_options(-Wall -Wextra -Wpedantic)

# ---------------------------------------------------------------------------
# 4. Output directories (useful for out-of-tree builds)
# ---------------------------------------------------------------------------
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ---------------------------------------------------------------------------
# 5. Include our custom CMake module helpers
# ---------------------------------------------------------------------------
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(ClibHelpers)

# ---------------------------------------------------------------------------
# 6. FetchContent example — pull a dependency from the internet
# ---------------------------------------------------------------------------
if(CLIB_ENABLE_JSON)
    include(FetchContent)
    # In a real project you'd fetch a JSON library here.
    # We demonstrate the pattern without adding an external dep:
    #   FetchContent_Declare(
    #       cjson
    #       GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git
    #       GIT_TAG        v1.7.18
    #   )
    #   FetchContent_MakeAvailable(cjson)
    message(STATUS "FetchContent: JSON library enabled (built-in parser)")
endif()

# ---------------------------------------------------------------------------
# 7. Platform checks
# ---------------------------------------------------------------------------
include(CheckIncludeFile)
check_include_file(dlfcn.h HAS_DLFCN_H)
check_include_file(malloc.h HAS_MALLOC_H)

if(CLIB_ENABLE_PLUGIN AND NOT HAS_DLFCN_H)
    message(WARNING "dlfcn.h not found — disabling plugin library")
    set(CLIB_ENABLE_PLUGIN OFF)
endif()

# ---------------------------------------------------------------------------
# 8. Subdirectories — each demonstrates a different CMake library type
# ---------------------------------------------------------------------------

# 8a. Static / Shared library (controlled by BUILD_SHARED_LIBS)
add_subdirectory(libs/math)

# 8b. Shared library with SOVERSION / VERSION
add_subdirectory(libs/strings)

# 8c. Object library — objects reused by multiple targets
add_subdirectory(libs/container)

# 8d. Header-only (interface) library + optional compiled component
if(CLIB_ENABLE_LOG)
    add_subdirectory(libs/log)
endif()

# 8e. FetchContent showcase
if(CLIB_ENABLE_JSON)
    add_subdirectory(libs/json)
endif()

# 8f. Platform-specific library (dlopen/dlclose)
if(CLIB_ENABLE_PLUGIN)
    add_subdirectory(libs/plugin)
endif()

# ---------------------------------------------------------------------------
# 9. Tests
# ---------------------------------------------------------------------------
if(CLIB_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# 10. Examples
# ---------------------------------------------------------------------------
if(CLIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# ---------------------------------------------------------------------------
# 11. Install rules with GNUInstallDirs
# ---------------------------------------------------------------------------
include(GNUInstallDirs)

install(DIRECTORY include/clib
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# ---------------------------------------------------------------------------
# 12. CMake package config (find_package support)
# ---------------------------------------------------------------------------
install(EXPORT clib-targets
    FILE clib-targets.cmake
    NAMESPACE clib::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clib
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/clib-config-version.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/clib-config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/clib-config.cmake"
    @ONLY
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/clib-config.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/clib-config-version.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/clib
)

# ---------------------------------------------------------------------------
# 13. CPack packaging
# ---------------------------------------------------------------------------
include(CPack)
set(CPACK_PACKAGE_NAME "clib")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
