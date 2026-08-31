# =============================================================================
# libs/json — library with custom compile definitions and platform checks
# Demonstrates:
#   - target_compile_definitions for preprocessor macros
#   - Platform-conditional sources
#   - Integration with FetchContent (pattern shown in root CMakeLists.txt)
#   - generator expressions for compile definitions
# =============================================================================
add_library(clib_json json.c)

target_include_directories(clib_json
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_definitions(clib_json
    PRIVATE
        CLIB_JSON_BUILD
    PUBLIC
        $<$<BOOL:${CLIB_ENABLE_JSON}>:CLIB_JSON_ENABLED>
)

set_target_properties(clib_json PROPERTIES
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/json.h"
)

install(TARGETS clib_json
    EXPORT clib-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
