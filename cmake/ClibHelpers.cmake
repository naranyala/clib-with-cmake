# =============================================================================
# cmake/ClibHelpers.cmake — custom utility functions
# Demonstrates:
#   - Custom CMake functions (macros vs functions)
#   - message() with STATUS / WARNING / FATAL_ERROR
#   - CMAKE_MATCH_VARIABLES
# =============================================================================

# clib_add_example(name source ...)
#   Convenience function: creates an executable, links against all enabled libs,
#   and adds it to the examples directory.
function(clib_add_example NAME)
    add_executable(${NAME} ${ARGN})

    set(_libs clib_math clib_strings clib_container)
    if(CLIB_ENABLE_LOG)
        list(APPEND _libs clib_log)
    endif()
    if(CLIB_ENABLE_JSON)
        list(APPEND _libs clib_json)
    endif()

    target_link_libraries(${NAME} PRIVATE ${_libs})
    set_target_properties(${NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endfunction()

# clib_add_test(name source ...)
#   Convenience function: creates a test executable, links against libs,
#   and registers it with CTest.
function(clib_add_test NAME)
    add_executable(${NAME} ${ARGN})

    set(_libs clib_math clib_strings clib_container)
    if(CLIB_ENABLE_LOG)
        list(APPEND _libs clib_log)
    endif()
    if(CLIB_ENABLE_JSON)
        list(APPEND _libs clib_json)
    endif()
    if(CLIB_ENABLE_PLUGIN)
        list(APPEND _libs clib_plugin)
    endif()

    target_link_libraries(${NAME} PRIVATE ${_libs})

    add_test(NAME ${NAME} COMMAND ${NAME})
    set_target_properties(${NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endfunction()
