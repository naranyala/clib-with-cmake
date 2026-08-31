#ifndef CLIB_VECTOR_H
#define CLIB_VECTOR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct clib_vector {
    void *data;
    size_t size;
    size_t capacity;
    size_t element_size;
} clib_vector_t;

clib_vector_t *clib_vector_create(size_t element_size);
void clib_vector_destroy(clib_vector_t *vec);
int clib_vector_push(clib_vector_t *vec, const void *element);
void *clib_vector_get(clib_vector_t *vec, size_t index);
size_t clib_vector_size(clib_vector_t *vec);
int clib_vector_resize(clib_vector_t *vec, size_t new_size);

#ifdef __cplusplus
}
#endif

#endif /* CLIB_VECTOR_H */
