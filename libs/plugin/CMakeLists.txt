# =============================================================================
# libs/plugin — platform-specific library using dlopen/dlclose
# Demonstrates:
#   - target_link_libraries with system libraries
#   - Platform checks (check_include_file)
#   - Conditional compilation based on platform features
# =============================================================================
add_library(clib_plugin plugin.c)

target_include_directories(clib_plugin
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(clib_plugin PRIVATE ${CMAKE_DL_LIBS})

set_target_properties(clib_plugin PROPERTIES
    PUBLIC_HEADER "${PROJECT_SOURCE_DIR}/include/clib/plugin.h"
)

install(TARGETS clib_plugin
    EXPORT clib-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/clib
)
