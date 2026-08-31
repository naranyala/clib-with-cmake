#ifndef CLIB_MATH_H
#define CLIB_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

int clib_add(int a, int b);
int clib_sub(int a, int b);
int clib_mul(int a, int b);
int clib_div(int a, int b, int *result);
int clib_mod(int a, int b, int *result);
int clib_factorial(int n);
int clib_fibonacci(int n);
int clib_gcd(int a, int b);
int clib_lcm(int a, int b);

#ifdef __cplusplus
}
#endif

#endif /* CLIB_MATH_H */
