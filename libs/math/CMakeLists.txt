# =============================================================================
# libs/math — STATIC or SHARED library (controlled by BUILD_SHARED_LIBS)
# Demonstrates:
#   - add_library with default (static) vs shared
#   - target_include_directories with generator expressions
# =============================================================================
add_library(clib_math math.c)

target_include_directories(clib_math
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_math PROPERTIES
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/math.h"
    POSITION_INDEPENDENT_CODE ON
)

install(TARGETS clib_math
    EXPORT clib-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
