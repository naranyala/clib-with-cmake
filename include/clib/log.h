#ifndef CLIB_LOG_H
#define CLIB_LOG_H

#include <stdio.h>
#include <stdarg.h>

typedef enum {
    CLIB_LOG_TRACE,
    CLIB_LOG_DEBUG,
    CLIB_LOG_INFO,
    CLIB_LOG_WARN,
    CLIB_LOG_ERROR,
    CLIB_LOG_FATAL
} clib_log_level_t;

#define CLIB_LOG(level, fmt, ...) \
    clib_log_print(level, __FILE__, __LINE__, fmt, ##__VA_ARGS__)

#define CLIB_TRACE(fmt, ...) CLIB_LOG(CLIB_LOG_TRACE, fmt, ##__VA_ARGS__)
#define CLIB_DEBUG(fmt, ...) CLIB_LOG(CLIB_LOG_DEBUG, fmt, ##__VA_ARGS__)
#define CLIB_INFO(fmt, ...)  CLIB_LOG(CLIB_LOG_INFO,  fmt, ##__VA_ARGS__)
#define CLIB_WARN(fmt, ...)  CLIB_LOG(CLIB_LOG_WARN,  fmt, ##__VA_ARGS__)
#define CLIB_ERROR(fmt, ...) CLIB_LOG(CLIB_LOG_ERROR, fmt, ##__VA_ARGS__)
#define CLIB_FATAL(fmt, ...) CLIB_LOG(CLIB_LOG_FATAL, fmt, ##__VA_ARGS__)

void clib_log_set_level(clib_log_level_t level);
void clib_log_set_output(FILE *fp);
void clib_log_print(clib_log_level_t level, const char *file, int line,
                    const char *fmt, ...);

#endif /* CLIB_LOG_H */
