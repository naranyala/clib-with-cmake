#include "clib/math.h"

int clib_add(int a, int b) { return a + b; }
int clib_sub(int a, int b) { return a - b; }
int clib_mul(int a, int b) { return a * b; }

int clib_div(int a, int b, int *result) {
    if (b == 0 || !result) return -1;
    *result = a / b;
    return 0;
}

int clib_mod(int a, int b, int *result) {
    if (b == 0 || !result) return -1;
    *result = a % b;
    return 0;
}

int clib_factorial(int n) {
    if (n < 0) return -1;
    if (n <= 1) return 1;
    int r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}

int clib_fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    int a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        int t = a + b;
        a = b;
        b = t;
    }
    return b;
}

int clib_gcd(int a, int b) {
    while (b != 0) { int t = b; b = a % b; a = t; }
    return a < 0 ? -a : a;
}

int clib_lcm(int a, int b) {
    if (a == 0 || b == 0) return 0;
    return (a / clib_gcd(a, b)) * b;
}
