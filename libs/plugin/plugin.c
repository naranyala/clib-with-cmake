#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "clib/plugin.h"

struct clib_plugin {
    void *handle;
};

static char last_error[256] = {0};

clib_plugin_t *clib_plugin_load(const char *path) {
    if (!path) { snprintf(last_error, sizeof(last_error), "null path"); return NULL; }

    void *handle = dlopen(path, RTLD_LAZY);
    if (!handle) {
        snprintf(last_error, sizeof(last_error), "%s", dlerror());
        return NULL;
    }

    clib_plugin_t *plugin = calloc(1, sizeof(clib_plugin_t));
    if (!plugin) { dlclose(handle); return NULL; }
    plugin->handle = handle;
    return plugin;
}

void *clib_plugin_symbol(clib_plugin_t *plugin, const char *name) {
    if (!plugin || !plugin->handle || !name) {
        snprintf(last_error, sizeof(last_error), "invalid args");
        return NULL;
    }
    dlerror();
    void *sym = dlsym(plugin->handle, name);
    const char *err = dlerror();
    if (err) {
        snprintf(last_error, sizeof(last_error), "%s", err);
        return NULL;
    }
    return sym;
}

void clib_plugin_unload(clib_plugin_t *plugin) {
    if (!plugin) return;
    if (plugin->handle) dlclose(plugin->handle);
    free(plugin);
}

const char *clib_plugin_error(void) {
    return last_error;
}
