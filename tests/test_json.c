#include <stdio.h>
#include <string.h>
#include "clib/json.h"

static int t_pass = 0, t_fail = 0;

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) == (b)) { t_pass++; } \
    else { t_fail++; printf("  FAIL: %s\n", msg); } \
} while (0)

int main(void) {
    printf("[test_json]\n");

    clib_json_t *root = clib_json_parse("{\"x\":1,\"y\":\"hello\",\"z\":true}");
    ASSERT_EQ(root != NULL, 1, "parse object");
    ASSERT_EQ(root->type, CLIB_JSON_OBJECT, "type object");

    clib_json_t *x = clib_json_get(root, "x");
    ASSERT_EQ(x != NULL, 1, "get x");
    ASSERT_EQ(x->type, CLIB_JSON_NUMBER, "x is number");
    ASSERT_EQ((int)x->value.number, 1, "x == 1");

    const char *y = clib_json_get_string(root, "y");
    ASSERT_EQ(y != NULL && strcmp(y, "hello") == 0, 1, "y == hello");

    ASSERT_EQ(clib_json_get_bool(root, "z"), 1, "z == true");
    ASSERT_EQ(clib_json_get(root, "missing"), NULL, "missing key");

    clib_json_t *arr = clib_json_parse("[1,2,3]");
    ASSERT_EQ(arr != NULL, 1, "parse array");
    ASSERT_EQ(arr->type, CLIB_JSON_ARRAY, "type array");
    ASSERT_EQ(arr->count, (size_t)3, "array count 3");
    clib_json_free(arr);

    clib_json_free(root);
    printf("  %d/%d passed\n", t_pass, t_pass + t_fail);
    return t_fail ? 1 : 0;
}
