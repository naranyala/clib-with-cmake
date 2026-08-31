#ifndef CLIB_PLUGIN_H
#define CLIB_PLUGIN_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct clib_plugin clib_plugin_t;
typedef void *(*clib_plugin_func_t)(void *);

clib_plugin_t *clib_plugin_load(const char *path);
void *clib_plugin_symbol(clib_plugin_t *plugin, const char *name);
void clib_plugin_unload(clib_plugin_t *plugin);
const char *clib_plugin_error(void);

#ifdef __cplusplus
}
#endif

#endif /* CLIB_PLUGIN_H */
