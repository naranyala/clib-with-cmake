#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "clib/strings.h"

static int t_pass = 0, t_fail = 0;

#define ASSERT_EQ(a, b, msg) do { \
    if ((a) == (b)) { t_pass++; } \
    else { t_fail++; printf("  FAIL: %s\n", msg); } \
} while (0)

int main(void) {
    printf("[test_strings]\n");
    ASSERT_EQ(clib_strlen("hello"), 5, "strlen");
    ASSERT_EQ(clib_strlen(""), 0, "strlen empty");
    ASSERT_EQ(clib_strlen(NULL), 0, "strlen null");

    char *dup = clib_strdup("test");
    ASSERT_EQ(dup != NULL, 1, "strdup not null");
    ASSERT_EQ(strcmp(dup, "test"), 0, "strdup content");
    free(dup);

    char buf[32] = "ab";
    clib_strcat(buf, "cd");
    ASSERT_EQ(strcmp(buf, "abcd"), 0, "strcat");

    char rev[] = "abc";
    clib_strrev(rev);
    ASSERT_EQ(strcmp(rev, "cba"), 0, "strrev");

    ASSERT_EQ(clib_strcmp("abc", "abc"), 0, "strcmp equal");
    ASSERT_EQ(clib_strcmp("abc", "abd") < 0, 1, "strcmp less");

    ASSERT_EQ(clib_strcasecmp("ABC", "abc"), 0, "strcasecmp");

    ASSERT_EQ(clib_strstr("hello world", "world") != NULL, 1, "strstr found");
    ASSERT_EQ(clib_strstr("hello", "xyz"), NULL, "strstr not found");

    int count = 0;
    char **parts = clib_strsplit("a,b,c", ',', &count);
    ASSERT_EQ(count, 3, "strsplit count");
    ASSERT_EQ(strcmp(parts[0], "a"), 0, "strsplit [0]");
    ASSERT_EQ(strcmp(parts[2], "c"), 0, "strsplit [2]");
    clib_strsplit_free(parts);

    printf("  %d/%d passed\n", t_pass, t_pass + t_fail);
    return t_fail ? 1 : 0;
}
