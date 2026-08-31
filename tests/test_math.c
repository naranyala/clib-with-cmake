#include <stdio.h>
#include "clib/math.h"

static int t_pass = 0, t_fail = 0;

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) == (b)) { t_pass++; } \
    else { t_fail++; printf("  FAIL: %s (expected %d, got %d)\n", msg, (b), (a)); } \
} while (0)

int main(void) {
    printf("[test_math]\n");
    ASSERT_EQ(clib_add(2, 3), 5, "add");
    ASSERT_EQ(clib_sub(10, 4), 6, "sub");
    ASSERT_EQ(clib_mul(3, 7), 21, "mul");

    int r;
    ASSERT_EQ(clib_div(20, 6, &r), 0, "div ok");
    ASSERT_EQ(r, 3, "div result");
    ASSERT_EQ(clib_div(1, 0, &r), -1, "div by zero");

    ASSERT_EQ(clib_factorial(5), 120, "factorial");
    ASSERT_EQ(clib_fibonacci(10), 55, "fibonacci");
    ASSERT_EQ(clib_gcd(48, 18), 6, "gcd");
    ASSERT_EQ(clib_lcm(4, 6), 12, "lcm");

    printf("  %d/%d passed\n", t_pass, t_pass + t_fail);
    return t_fail ? 1 : 0;
}
