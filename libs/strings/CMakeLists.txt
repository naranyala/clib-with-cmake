# =============================================================================
# libs/strings — SHARED library with VERSION / SOVERSION
# Demonstrates:
#   - Explicit SHARED library type
#   - SOVERSION for ABI compatibility
#   - VERSION for release tracking
#   - PRIVATE vs PUBLIC vs INTERFACE dependencies
# =============================================================================
add_library(clib_strings SHARED strings.c)

target_include_directories(clib_strings
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_strings PROPERTIES
    VERSION   ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/strings.h"
)

install(TARGETS clib_strings
    EXPORT clib-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
