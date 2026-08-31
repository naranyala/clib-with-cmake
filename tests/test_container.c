#include <stdio.h>
#include "clib/vector.h"

static int t_pass = 0, t_fail = 0;

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) == (b)) { t_pass++; } \
    else { t_fail++; printf("  FAIL: %s\n", msg); } \
} while (0)

int main(void) {
    printf("[test_container]\n");
    clib_vector_t *vec = clib_vector_create(sizeof(int));
    ASSERT_EQ(vec != NULL, 1, "create");
    ASSERT_EQ(clib_vector_size(vec), 0, "empty size");

    for (int i = 0; i < 20; i++) clib_vector_push(vec, &i);
    ASSERT_EQ(clib_vector_size(vec), 20, "size after push");

    int *v = clib_vector_get(vec, 5);
    ASSERT_EQ(v != NULL && *v == 5, 1, "get(5)");

    ASSERT_EQ(clib_vector_get(vec, 99), NULL, "get out of bounds");

    clib_vector_resize(vec, 3);
    ASSERT_EQ(clib_vector_size(vec), 3, "resize smaller");

    clib_vector_destroy(vec);
    printf("  %d/%d passed\n", t_pass, t_pass + t_fail);
    return t_fail ? 1 : 0;
}
