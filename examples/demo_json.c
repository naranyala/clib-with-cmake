#include <stdio.h>
#include "clib/json.h"

int main(void) {
    printf("=== json library demo ===\n\n");

    const char *json_str =
        "{"
        "  \"name\": \"clib\","
        "  \"version\": 2.0,"
        "  \"debug\": true,"
        "  \"tags\": [\"cmake\", \"c\", \"library\"],"
        "  \"author\": {"
        "    \"name\": \"Developer\","
        "    \"email\": \"dev@example.com\""
        "  }"
        "}";

    printf("parsing: %s\n\n", json_str);

    clib_json_t *root = clib_json_parse(json_str);
    if (!root) {
        printf("parse failed!\n");
        return 1;
    }

    const char *name = clib_json_get_string(root, "name");
    double version = clib_json_get_number(root, "version");
    int debug = clib_json_get_bool(root, "debug");

    printf("name:    %s\n", name ? name : "(null)");
    printf("version: %.1f\n", version);
    printf("debug:   %s\n", debug ? "true" : "false");

    clib_json_t *author = clib_json_get(root, "author");
    if (author) {
        printf("author:  %s <%s>\n",
               clib_json_get_string(author, "name"),
               clib_json_get_string(author, "email"));
    }

    printf("\nmanual stringify:\n");
    printf("{\"name\":\"%s\",\"version\":%.1f}\n", name, version);

    clib_json_free(root);
    printf("\njson freed\n");
    return 0;
}
