# clib

A C11 library collection built with CMake — serves as both a working starter project and a showcase of CMake build system capabilities.

## Project Structure

```
clib/
├── CMakeLists.txt                # Root: options, platform checks, install, CPack
├── CMakePresets.json             # Build presets (debug/release/shared/minimal)
├── cmake/
│   ├── ClibHelpers.cmake         # Custom clib_add_example() / clib_add_test()
│   └── clib-config.cmake.in      # find_package() config template
├── include/clib/
│   ├── math.h                    # Arithmetic & number theory
│   ├── strings.h                 # String manipulation
│   ├── vector.h                  # Generic dynamic array
│   ├── log.h                     # Header-only logging + compiled backend
│   ├── json.h                    # JSON parser / serializer
│   └── plugin.h                  # dlopen-based plugin loader
├── libs/
│   ├── math/                     # STATIC or SHARED (BUILD_SHARED_LIBS)
│   ├── strings/                  # SHARED with VERSION / SOVERSION
│   ├── container/                # OBJECT library + static library
│   ├── log/                      # INTERFACE (header-only) + compiled
│   ├── json/                     # Compile definitions, generator expressions
│   └── plugin/                   # Platform-specific (dlopen)
├── examples/                     # One demo per library
└── tests/                        # One test per library, CTest integrated
```

## Libraries

### math

Integer arithmetic and number-theory utilities.

```c
#include "clib/math.h"

int clib_add(int a, int b);
int clib_sub(int a, int b);
int clib_mul(int a, int b);
int clib_div(int a, int b, int *result);  // returns -1 on divide-by-zero
int clib_mod(int a, int b, int *result);
int clib_factorial(int n);
int clib_fibonacci(int n);
int clib_gcd(int a, int b);
int clib_lcm(int a, int b);
```

### strings

Custom string functions (own implementations, no libc dependency for string ops).

```c
#include "clib/strings.h"

size_t      clib_strlen(const char *s);
char       *clib_strdup(const char *s);           // heap-allocated copy
char       *clib_strcat(char *dest, const char *src);
char       *clib_strrev(char *s);
int         clib_strcmp(const char *a, const char *b);
int         clib_strcasecmp(const char *a, const char *b);  // case-insensitive
char       *clib_strchr(const char *s, int c);
char       *clib_strstr(const char *haystack, const char *needle);
char      **clib_strsplit(const char *s, char delim, int *count);
void        clib_strsplit_free(char **parts);
```

### container

Generic dynamic array (void pointer based).

```c
#include "clib/vector.h"

typedef struct clib_vector {
    void  *data;
    size_t size;
    size_t capacity;
    size_t element_size;
} clib_vector_t;

clib_vector_t *clib_vector_create(size_t element_size);  // initial capacity 16
void           clib_vector_destroy(clib_vector_t *vec);
int            clib_vector_push(clib_vector_t *vec, const void *element);
void          *clib_vector_get(clib_vector_t *vec, size_t index);  // NULL if out of bounds
size_t         clib_vector_size(clib_vector_t *vec);
int            clib_vector_resize(clib_vector_t *vec, size_t new_size);
```

### log

Level-based logging with timestamps, file/line, and configurable output.

```c
#include "clib/log.h"

typedef enum {
    CLIB_LOG_TRACE, CLIB_LOG_DEBUG, CLIB_LOG_INFO,
    CLIB_LOG_WARN,  CLIB_LOG_ERROR, CLIB_LOG_FATAL
} clib_log_level_t;

// Convenience macros (auto file + line)
CLIB_TRACE("message %d", val);
CLIB_DEBUG("message");
CLIB_INFO("message");
CLIB_WARN("message");
CLIB_ERROR("message");
CLIB_FATAL("message");

// Configuration
void clib_log_set_level(clib_log_level_t level);  // default: INFO
void clib_log_set_output(FILE *fp);                // default: stderr

// Low-level
void clib_log_print(clib_log_level_t level, const char *file,
                    int line, const char *fmt, ...);
```

### json

Minimal recursive-descent JSON parser/serializer. Supports objects, arrays, strings, numbers, booleans, and null.

```c
#include "clib/json.h"

typedef enum {
    CLIB_JSON_NULL, CLIB_JSON_BOOL, CLIB_JSON_NUMBER,
    CLIB_JSON_STRING, CLIB_JSON_ARRAY, CLIB_JSON_OBJECT
} clib_json_type_t;

clib_json_t  *clib_json_parse(const char *json);
void          clib_json_free(clib_json_t *json);
clib_json_t  *clib_json_get(clib_json_t *json, const char *key);
const char   *clib_json_get_string(clib_json_t *json, const char *key);
double        clib_json_get_number(clib_json_t *json, const char *key);
int           clib_json_get_bool(clib_json_t *json, const char *key);
char         *clib_json_stringify(clib_json_t *json, int pretty);  // caller frees
```

### plugin

Thin wrapper around `dlopen`/`dlsym`/`dlclose` for runtime plugin loading.

```c
#include "clib/plugin.h"

typedef struct clib_plugin clib_plugin_t;        // opaque
typedef void *(*clib_plugin_func_t)(void *);

clib_plugin_t *clib_plugin_load(const char *path);
void          *clib_plugin_symbol(clib_plugin_t *plugin, const char *name);
void           clib_plugin_unload(clib_plugin_t *plugin);
const char    *clib_plugin_error(void);           // last error string
```

Requires `dlfcn.h`. Auto-disabled on platforms without it.

## Quick Start

### Build

```bash
cmake -B build -S .
cmake --build build
```

### Run tests

```bash
ctest --test-dir build
```

### Run examples

```bash
./build/bin/demo_math
./build/bin/demo_strings
./build/bin/demo_container
./build/bin/demo_log
./build/bin/demo_json
```

### Install (system-wide)

```bash
cmake --build build --target install
```

After install, other CMake projects can use:

```cmake
find_package(clib REQUIRED)
target_link_libraries(myapp PRIVATE clib::clib_math clib::clib_strings)
```

## CMake Options

| Option | Default | Description |
|---|---|---|
| `BUILD_SHARED_LIBS` | `OFF` | Build shared libraries (`.so`/`.dylib`) instead of static (`.a`) |
| `CLIB_BUILD_EXAMPLES` | `ON` | Build example programs |
| `CLIB_BUILD_TESTS` | `ON` | Build tests and register with CTest |
| `CLIB_ENABLE_LOG` | `ON` | Build the logging library |
| `CLIB_ENABLE_JSON` | `ON` | Build the JSON library |
| `CLIB_ENABLE_PLUGIN` | `ON` | Build the plugin library (requires `dlfcn.h`) |

Override with `-D`:

```bash
cmake -B build -S . -DCLIB_ENABLE_LOG=OFF -DBUILD_SHARED_LIBS=ON
```

## CMake Presets

Presets provide pre-configured build configurations.

| Preset | Build dir | Description |
|---|---|---|
| `default` | `build/default` | Static libs, examples + tests enabled |
| `shared` | `build/shared` | Shared libraries (`.so`/`.dylib`) |
| `debug` | `build/debug` | Debug symbols + AddressSanitizer |
| `release` | `build/release` | Optimized release (`-O2 -DNDEBUG`) |
| `minimal` | `build/minimal` | Only math + container, no extras |

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset default
```

Requires CMake >= 3.25.

## CMake Build System Features Demonstrated

This project deliberately showcases different CMake patterns across its modules:

| Feature | Where |
|---|---|
| `BUILD_SHARED_LIBS` toggle | `libs/math/` |
| `SOVERSION` / `VERSION` | `libs/strings/` |
| `OBJECT` library | `libs/container/` |
| `INTERFACE` (header-only) library | `libs/log/` |
| `FetchContent` pattern | Root `CMakeLists.txt` (commented example) |
| `check_include_file` platform checks | Root `CMakeLists.txt` |
| `target_compile_definitions` + generator expressions | `libs/json/` |
| Custom CMake functions | `cmake/ClibHelpers.cmake` |
| `GNUInstallDirs` + `install(EXPORT)` | Root + each `libs/*/CMakeLists.txt` |
| `CMakePackageConfigHelpers` | Root (`clib-config.cmake.in`) |
| `CMakePresets.json` | Project root |
| `option()` feature flags | Root `CMakeLists.txt` |
| CPack packaging | Root `CMakeLists.txt` |
| CTest integration | `tests/CMakeLists.txt` |
| `$<BUILD_INTERFACE>` / `$<INSTALL_INTERFACE>` | Every library target |
| Conditional `add_subdirectory()` | Root (log/json/plugin) |

## Directory Layout Explained

```
include/clib/     Public headers — the API consumers include these
libs/             One subdirectory per library, each with its own CMakeLists.txt
cmake/            Reusable CMake modules and package config templates
examples/         One demo program per library, linked against the libraries
tests/            One test file per library, registered with CTest
build/            Generated by CMake (gitignored)
```

## License

No license specified. Add one as needed.
