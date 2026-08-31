# =============================================================================
# libs/log — INTERFACE (header-only) library + compiled component
# Demonstrates:
#   - add_library(... INTERFACE ...) for header-only usage
#   - Conditional: interface-only OR compiled library
#   - INTERFACE_LINK_LIBRARIES for transitive dependencies
# =============================================================================

# Header-only interface library — no compilation needed
add_library(clib_log_headers INTERFACE)

target_include_directories(clib_log_headers
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Full compiled library with log.c
add_library(clib_log log.c)

target_include_directories(clib_log
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_log PROPERTIES
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/log.h"
)

install(TARGETS clib_log clib_log_headers
    EXPORT clib-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
