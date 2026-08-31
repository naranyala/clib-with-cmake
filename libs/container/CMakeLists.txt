# =============================================================================
# libs/container — OBJECT library
# Demonstrates:
#   - add_library(... OBJECT ...)
#   - Object libraries can be linked into other targets (no separate .a/.so)
#   - Objects are compiled once, reused everywhere
#   - POSITION_INDEPENDENT_CODE for linking into shared libraries
# =============================================================================
add_library(clib_container_objs OBJECT vector.c)

target_include_directories(clib_container_objs
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_container_objs PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Also create a proper static/shared library from the same sources
# so users can link against it as a normal library
add_library(clib_container vector.c)

target_include_directories(clib_container
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_container PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/vector.h"
)

install(TARGETS clib_container
    EXPORT clib-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
