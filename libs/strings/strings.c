#include <stdlib.h>
#include <string.h>
#include "clib/strings.h"

size_t clib_strlen(const char *s) {
    if (!s) return 0;
    const char *p = s;
    while (*p) p++;
    return (size_t)(p - s);
}

char *clib_strdup(const char *s) {
    if (!s) return NULL;
    size_t len = clib_strlen(s);
    char *dup = malloc(len + 1);
    if (dup) { memcpy(dup, s, len + 1); }
    return dup;
}

char *clib_strcat(char *dest, const char *src) {
    if (!dest || !src) return dest;
    char *d = dest;
    while (*d) d++;
    while ((*d++ = *src++)) ;
    return dest;
}

char *clib_strrev(char *s) {
    if (!s) return NULL;
    size_t len = clib_strlen(s);
    for (size_t i = 0; i < len / 2; i++) {
        char tmp = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = tmp;
    }
    return s;
}

int clib_strcmp(const char *a, const char *b) {
    if (!a || !b) return (a != b);
    while (*a && *a == *b) { a++; b++; }
    return *(unsigned char *)a - *(unsigned char *)b;
}

int clib_strcasecmp(const char *a, const char *b) {
    if (!a || !b) return (a != b);
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return ca - cb;
        a++; b++;
    }
    return *(unsigned char *)a - *(unsigned char *)b;
}

char *clib_strchr(const char *s, int c) {
    if (!s) return NULL;
    while (*s) {
        if (*s == (char)c) return (char *)s;
        s++;
    }
    return (c == '\0') ? (char *)s : NULL;
}

char *clib_strstr(const char *haystack, const char *needle) {
    if (!haystack || !needle) return NULL;
    if (!*needle) return (char *)haystack;
    for (; *haystack; haystack++) {
        const char *h = haystack, *n = needle;
        while (*h && *n && *h == *n) { h++; n++; }
        if (!*n) return (char *)haystack;
    }
    return NULL;
}

char **clib_strsplit(const char *s, char delim, int *count) {
    if (!s || !count) return NULL;
    int max = 32;
    char **result = malloc(sizeof(char *) * max);
    if (!result) return NULL;
    int n = 0;
    const char *start = s;
    while (*s) {
        if (*s == delim) {
            size_t len = (size_t)(s - start);
            result[n] = malloc(len + 1);
            memcpy(result[n], start, len);
            result[n][len] = '\0';
            n++;
            if (n >= max) {
                max *= 2;
                result = realloc(result, sizeof(char *) * max);
            }
            start = s + 1;
        }
        s++;
    }
    size_t len = (size_t)(s - start);
    result[n] = malloc(len + 1);
    memcpy(result[n], start, len);
    result[n][len] = '\0';
    n++;
    *count = n;
    return result;
}

void clib_strsplit_free(char **parts) {
    if (!parts) return;
    for (int i = 0; parts[i]; i++) free(parts[i]);
    free(parts);
}
