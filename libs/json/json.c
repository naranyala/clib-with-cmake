#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "clib/json.h"

static void write_value(FILE *fp, clib_json_t *j, int pretty, int depth);

static const char *skip_ws(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}

static clib_json_t *parse_value(const char **json);
static clib_json_t *parse_object(const char **json);
static clib_json_t *parse_array(const char **json);

static clib_json_t *json_create(clib_json_type_t type) {
    clib_json_t *j = calloc(1, sizeof(clib_json_t));
    if (j) j->type = type;
    return j;
}

static char *parse_string_raw(const char **json) {
    if (**json != '"') return NULL;
    (*json)++;
    const char *start = *json;
    while (**json && **json != '"') {
        if (**json == '\\') (*json)++;
        (*json)++;
    }
    size_t len = (size_t)(*json - start);
    char *s = malloc(len + 1);
    if (s) { memcpy(s, start, len); s[len] = '\0'; }
    if (**json == '"') (*json)++;
    return s;
}

static clib_json_t *parse_object(const char **json) {
    if (**json != '{') return NULL;
    (*json)++;
    clib_json_t *obj = json_create(CLIB_JSON_OBJECT);
    if (!obj) return NULL;

    size_t cap = 8;
    obj->value.items = calloc(cap, sizeof(clib_json_t));
    obj->count = 0;

    *json = skip_ws(*json);
    if (**json == '}') { (*json)++; return obj; }

    while (1) {
        *json = skip_ws(*json);
        char *key = parse_string_raw(json);
        *json = skip_ws(*json);
        if (**json != ':') { free(key); clib_json_free(obj); return NULL; }
        (*json)++;
        clib_json_t *val = parse_value(json);

        if (obj->count >= cap) {
            cap *= 2;
            obj->value.items = realloc(obj->value.items, cap * sizeof(clib_json_t));
        }
        obj->value.items[obj->count] = *val;
        obj->value.items[obj->count].key = key;
        obj->count++;
        free(val);

        *json = skip_ws(*json);
        if (**json == ',') { (*json)++; continue; }
        if (**json == '}') { (*json)++; break; }
        break;
    }
    return obj;
}

static clib_json_t *parse_array(const char **json) {
    if (**json != '[') return NULL;
    (*json)++;
    clib_json_t *arr = json_create(CLIB_JSON_ARRAY);
    if (!arr) return NULL;

    size_t cap = 8;
    arr->value.items = calloc(cap, sizeof(clib_json_t));
    arr->count = 0;

    *json = skip_ws(*json);
    if (**json == ']') { (*json)++; return arr; }

    while (1) {
        *json = skip_ws(*json);
        clib_json_t *val = parse_value(json);
        if (arr->count >= cap) {
            cap *= 2;
            arr->value.items = realloc(arr->value.items, cap * sizeof(clib_json_t));
        }
        arr->value.items[arr->count++] = *val;
        free(val);
        *json = skip_ws(*json);
        if (**json == ',') { (*json)++; continue; }
        if (**json == ']') { (*json)++; break; }
        break;
    }
    return arr;
}

static clib_json_t *parse_number(const char **json) {
    clib_json_t *j = json_create(CLIB_JSON_NUMBER);
    if (!j) return NULL;
    char *end;
    j->value.number = strtod(*json, &end);
    *json = end;
    return j;
}

static clib_json_t *parse_value(const char **json) {
    *json = skip_ws(*json);
    if (**json == '"') {
        clib_json_t *j = json_create(CLIB_JSON_STRING);
        if (j) j->value.string = parse_string_raw(json);
        return j;
    }
    if (**json == '{') return parse_object(json);
    if (**json == '[') return parse_array(json);
    if (strncmp(*json, "true", 4) == 0) {
        *json += 4;
        clib_json_t *j = json_create(CLIB_JSON_BOOL);
        if (j) j->value.bool_val = 1;
        return j;
    }
    if (strncmp(*json, "false", 5) == 0) {
        *json += 5;
        return json_create(CLIB_JSON_BOOL);
    }
    if (strncmp(*json, "null", 4) == 0) {
        *json += 4;
        return json_create(CLIB_JSON_NULL);
    }
    if (isdigit(**json) || **json == '-') return parse_number(json);
    return NULL;
}

clib_json_t *clib_json_parse(const char *json) {
    if (!json) return NULL;
    const char *p = json;
    return parse_value(&p);
}

void clib_json_free(clib_json_t *json) {
    if (!json) return;
    if (json->type == CLIB_JSON_STRING) {
        free(json->value.string);
    } else if (json->type == CLIB_JSON_OBJECT || json->type == CLIB_JSON_ARRAY) {
        for (size_t i = 0; i < json->count; i++) {
            free(json->value.items[i].key);
            json->value.items[i].key = NULL;
            if (json->value.items[i].type == CLIB_JSON_STRING)
                free(json->value.items[i].value.string);
            else if (json->value.items[i].type == CLIB_JSON_OBJECT ||
                     json->value.items[i].type == CLIB_JSON_ARRAY)
                clib_json_free(&json->value.items[i]);
        }
        free(json->value.items);
    }
    free(json->key);
}

clib_json_t *clib_json_get(clib_json_t *json, const char *key) {
    if (!json || !key) return NULL;
    if (json->type == CLIB_JSON_OBJECT) {
        for (size_t i = 0; i < json->count; i++) {
            if (json->value.items[i].key &&
                strcmp(json->value.items[i].key, key) == 0)
                return &json->value.items[i];
        }
    }
    return NULL;
}

const char *clib_json_get_string(clib_json_t *json, const char *key) {
    clib_json_t *item = clib_json_get(json, key);
    return (item && item->type == CLIB_JSON_STRING) ? item->value.string : NULL;
}

double clib_json_get_number(clib_json_t *json, const char *key) {
    clib_json_t *item = clib_json_get(json, key);
    return (item && item->type == CLIB_JSON_NUMBER) ? item->value.number : 0;
}

int clib_json_get_bool(clib_json_t *json, const char *key) {
    clib_json_t *item = clib_json_get(json, key);
    return (item && item->type == CLIB_JSON_BOOL) ? item->value.bool_val : 0;
}

static void write_string(FILE *fp, const char *s) {
    fputc('"', fp);
    while (*s) {
        if (*s == '"') fprintf(fp, "\\\"");
        else if (*s == '\\') fprintf(fp, "\\\\");
        else if (*s == '\n') fprintf(fp, "\\n");
        else fputc(*s, fp);
        s++;
    }
    fputc('"', fp);
}

static void write_value(FILE *fp, clib_json_t *j, int pretty, int depth) {
    if (!j) { fprintf(fp, "null"); return; }
    switch (j->type) {
        case CLIB_JSON_NULL:   fprintf(fp, "null"); break;
        case CLIB_JSON_BOOL:   fprintf(fp, j->value.bool_val ? "true" : "false"); break;
        case CLIB_JSON_NUMBER: fprintf(fp, "%g", j->value.number); break;
        case CLIB_JSON_STRING: write_string(fp, j->value.string); break;
        case CLIB_JSON_ARRAY:
            fprintf(fp, "[");
            for (size_t i = 0; i < j->count; i++) {
                if (i) fprintf(fp, ",");
                write_value(fp, &j->value.items[i], pretty, depth + 1);
            }
            fprintf(fp, "]");
            break;
        case CLIB_JSON_OBJECT:
            fprintf(fp, "{");
            for (size_t i = 0; i < j->count; i++) {
                if (i) fprintf(fp, ",");
                if (pretty) fprintf(fp, "\n%*s", (depth + 1) * 2, "");
                write_string(fp, j->value.items[i].key);
                fprintf(fp, ":");
                write_value(fp, &j->value.items[i], pretty, depth + 1);
            }
            if (pretty && j->count) fprintf(fp, "\n%*s", depth * 2, "");
            fprintf(fp, "}");
            break;
    }
}

char *clib_json_stringify(clib_json_t *json, int pretty) {
    if (!json) return NULL;
    FILE *fp = tmpfile();
    if (!fp) return NULL;
    write_value(fp, json, pretty, 0);
    long len = ftell(fp);
    rewind(fp);
    char *buf = malloc((size_t)len + 1);
    if (buf) {
        fread(buf, 1, (size_t)len, fp);
        buf[len] = '\0';
    }
    fclose(fp);
    return buf;
}
