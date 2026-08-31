#ifndef CLIB_JSON_H
#define CLIB_JSON_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    CLIB_JSON_NULL,
    CLIB_JSON_BOOL,
    CLIB_JSON_NUMBER,
    CLIB_JSON_STRING,
    CLIB_JSON_ARRAY,
    CLIB_JSON_OBJECT
} clib_json_type_t;

typedef struct clib_json {
    clib_json_type_t type;
    union {
        int bool_val;
        double number;
        char *string;
        struct clib_json *items;
    } value;
    char *key;
    size_t count;
} clib_json_t;

clib_json_t *clib_json_parse(const char *json);
void clib_json_free(clib_json_t *json);
clib_json_t *clib_json_get(clib_json_t *json, const char *key);
const char *clib_json_get_string(clib_json_t *json, const char *key);
double clib_json_get_number(clib_json_t *json, const char *key);
int clib_json_get_bool(clib_json_t *json, const char *key);
char *clib_json_stringify(clib_json_t *json, int pretty);

#ifdef __cplusplus
}
#endif

#endif /* CLIB_JSON_H */
