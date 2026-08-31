#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include "clib/log.h"

static clib_log_level_t current_level = CLIB_LOG_INFO;
static FILE *log_output = NULL;

static const char *level_names[] = {
    "TRACE", "DEBUG", "INFO", "WARN", "ERROR", "FATAL"
};

void clib_log_set_level(clib_log_level_t level) {
    current_level = level;
}

void clib_log_set_output(FILE *fp) {
    log_output = fp ? fp : stderr;
}

void clib_log_print(clib_log_level_t level, const char *file, int line,
                    const char *fmt, ...) {
    if (level < current_level) return;

    FILE *out = log_output ? log_output : stderr;
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%H:%M:%S", t);

    fprintf(out, "[%s] [%s] %s:%d: ", timebuf, level_names[level], file, line);

    va_list args;
    va_start(args, fmt);
    vfprintf(out, fmt, args);
    va_end(args);

    fprintf(out, "\n");
    fflush(out);
}
