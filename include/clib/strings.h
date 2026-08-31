#ifndef CLIB_STRINGS_H
#define CLIB_STRINGS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t clib_strlen(const char *s);
char *clib_strdup(const char *s);
char *clib_strcat(char *dest, const char *src);
char *clib_strrev(char *s);
int clib_strcmp(const char *a, const char *b);
int clib_strcasecmp(const char *a, const char *b);
char *clib_strchr(const char *s, int c);
char *clib_strstr(const char *haystack, const char *needle);
char **clib_strsplit(const char *s, char delim, int *count);
void clib_strsplit_free(char **parts);

#ifdef __cplusplus
}
#endif

#endif /* CLIB_STRINGS_H */
