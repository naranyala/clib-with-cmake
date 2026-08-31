#include <stdio.h>
#include "clib/log.h"

int main(void) {
    printf("=== log library demo ===\n\n");

    printf("default level (INFO):\n");
    CLIB_TRACE("this should NOT appear");
    CLIB_DEBUG("this should NOT appear");
    CLIB_INFO("application started (this appears)");
    CLIB_WARN("disk space low (this appears)");
    CLIB_ERROR("something went wrong (this appears)");
    CLIB_FATAL("critical failure (this appears)");

    printf("\nsetting level to TRACE:\n");
    clib_log_set_level(CLIB_LOG_TRACE);
    CLIB_TRACE("trace message (now appears)");
    CLIB_DEBUG("debug message (now appears)");
    CLIB_INFO("info message (appears)");

    printf("\nredirecting log output to stdout:\n");
    clib_log_set_output(stdout);
    CLIB_INFO("this goes to stdout");

    return 0;
}
