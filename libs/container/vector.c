#include <stdlib.h>
#include <string.h>
#include "clib/vector.h"

clib_vector_t *clib_vector_create(size_t element_size) {
    if (element_size == 0) return NULL;
    clib_vector_t *vec = calloc(1, sizeof(clib_vector_t));
    if (!vec) return NULL;
    vec->element_size = element_size;
    vec->capacity = 16;
    vec->data = malloc(element_size * vec->capacity);
    if (!vec->data) { free(vec); return NULL; }
    return vec;
}

void clib_vector_destroy(clib_vector_t *vec) {
    if (!vec) return;
    free(vec->data);
    free(vec);
}

int clib_vector_push(clib_vector_t *vec, const void *element) {
    if (!vec || !element) return -1;
    if (vec->size >= vec->capacity) {
        size_t new_cap = vec->capacity * 2;
        void *new_data = realloc(vec->data, vec->element_size * new_cap);
        if (!new_data) return -1;
        vec->data = new_data;
        vec->capacity = new_cap;
    }
    void *dest = (char *)vec->data + (vec->size * vec->element_size);
    memcpy(dest, element, vec->element_size);
    vec->size++;
    return 0;
}

void *clib_vector_get(clib_vector_t *vec, size_t index) {
    if (!vec || index >= vec->size) return NULL;
    return (char *)vec->data + (index * vec->element_size);
}

size_t clib_vector_size(clib_vector_t *vec) {
    return vec ? vec->size : 0;
}

int clib_vector_resize(clib_vector_t *vec, size_t new_size) {
    if (!vec) return -1;
    if (new_size > vec->capacity) {
        void *new_data = realloc(vec->data, vec->element_size * new_size);
        if (!new_data) return -1;
        vec->data = new_data;
        vec->capacity = new_size;
    }
    vec->size = new_size;
    return 0;
}
