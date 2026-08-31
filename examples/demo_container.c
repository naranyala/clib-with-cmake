#include <stdio.h>
#include "clib/vector.h"

int main(void) {
    printf("=== vector (container) library demo ===\n\n");

    clib_vector_t *vec = clib_vector_create(sizeof(int));
    printf("created vector (element_size=%zu)\n\n", vec->element_size);

    for (int i = 0; i < 10; i++) {
        clib_vector_push(vec, &i);
    }
    printf("pushed 10 elements, size=%zu, capacity=%zu\n\n", vec->size, vec->capacity);

    printf("contents:");
    for (size_t i = 0; i < clib_vector_size(vec); i++) {
        int *val = clib_vector_get(vec, i);
        printf(" %d", *val);
    }
    printf("\n");

    clib_vector_resize(vec, 5);
    printf("\nresized to 5, size=%zu\n", vec->size);

    printf("after resize:");
    for (size_t i = 0; i < clib_vector_size(vec); i++) {
        int *val = clib_vector_get(vec, i);
        printf(" %d", *val);
    }
    printf("\n");

    clib_vector_destroy(vec);
    printf("\nvector destroyed\n");
    return 0;
}
