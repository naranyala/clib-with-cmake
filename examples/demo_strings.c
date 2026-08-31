#include <stdio.h>
#include <stdlib.h>
#include "clib/strings.h"

int main(void) {
    printf("=== strings library demo ===\n\n");

    printf("strlen(\"hello\")        = %zu\n", clib_strlen("hello"));

    char *dup = clib_strdup("CMake is great");
    printf("strdup(\"CMake is great\") = \"%s\"\n", dup);
    free(dup);

    char buf[64] = "Hello";
    clib_strcat(buf, ", World!");
    printf("strcat(buf, \", World!\") = \"%s\"\n", buf);

    char rev[] = "abcdef";
    clib_strrev(rev);
    printf("strrev(\"abcdef\")       = \"%s\"\n", rev);

    printf("strcmp(\"abc\",\"abc\")   = %d\n", clib_strcmp("abc", "abc"));
    printf("strcmp(\"abc\",\"abd\")   = %d\n", clib_strcmp("abc", "abd"));
    printf("strcasecmp(\"ABC\",\"abc\") = %d\n", clib_strcasecmp("ABC", "abc"));

    const char *found = clib_strstr("hello world", "world");
    printf("strstr(\"hello world\",\"world\") = \"%s\"\n", found ? found : "(null)");

    int count = 0;
    char **parts = clib_strsplit("one,two,three,four", ',', &count);
    printf("strsplit(\"one,two,three,four\") = [%d parts]:\n", count);
    for (int i = 0; i < count; i++) {
        printf("  [%d] \"%s\"\n", i, parts[i]);
    }
    clib_strsplit_free(parts);

    return 0;
}
