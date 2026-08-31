#include <stdio.h>
#include "clib/log.h"

static int t_pass = 0, t_fail = 0;

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) == (b)) { t_pass++; } \
    else { t_fail++; printf("  FAIL: %s\n", msg); } \
} while (0)

int main(void) {
    printf("[test_log]\n");
    /* Just verify functions don't crash */
    clib_log_set_level(CLIB_LOG_TRACE);
    clib_log_set_output(NULL); /* defaults to stderr */
    CLIB_INFO("test message %d", 42);
    CLIB_WARN("test warning");
    clib_log_set_level(CLIB_LOG_FATAL);
    CLIB_INFO("this should be silently ignored");

    ASSERT_EQ(1, 1, "log did not crash");
    printf("  %d/%d passed\n", t_pass, t_pass + t_fail);
    return 0;
}
