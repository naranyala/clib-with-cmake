#include <stdio.h>
#include "clib/math.h"

int main(void) {
    printf("=== math library demo ===\n\n");
    printf("add(17, 25)       = %d\n", clib_add(17, 25));
    printf("sub(100, 42)      = %d\n", clib_sub(100, 42));
    printf("mul(6, 7)         = %d\n", clib_mul(6, 7));

    int q;
    clib_div(100, 7, &q);
    printf("div(100, 7)       = %d\n", q);

    clib_mod(100, 7, &q);
    printf("mod(100, 7)       = %d\n", q);

    printf("factorial(10)     = %d\n", clib_factorial(10));
    printf("fibonacci(15)     = %d\n", clib_fibonacci(15));
    printf("gcd(48, 18)       = %d\n", clib_gcd(48, 18));
    printf("lcm(4, 6)         = %d\n", clib_lcm(4, 6));
    return 0;
}
