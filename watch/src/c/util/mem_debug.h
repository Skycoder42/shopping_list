#pragma once
// Leak and heap-overflow tracker. In MEM_DEBUG builds the wscript
// force-includes this header into every file (-include), so every malloc/free
// in the app is tracked.
#include <stdlib.h> // IWYU pragma: keep

#ifdef MEM_DEBUG
#include <stddef.h>

void mem_debug_free(void *ptr, const char *file, int line);
void *mem_debug_malloc(size_t size, const char *file, int line)
    __attribute__((__malloc__, __malloc__(mem_debug_free, 1),
                   __alloc_size__(1)));
void *mem_debug_calloc(size_t count, size_t size, const char *file, int line)
    __attribute__((__malloc__, __malloc__(mem_debug_free, 1),
                   __alloc_size__(1, 2)));
void *mem_debug_realloc(void *ptr, size_t size, const char *file, int line)
    __attribute__((__alloc_size__(2)));
// Checks the guard words of all live blocks. Crashes on corruption.
void mem_debug_check_all(void);
// Logs every block that is still allocated, plus totals. Call at the end of
// main().
void mem_debug_report(void);

#define malloc(size) mem_debug_malloc((size), __FILE_NAME__, __LINE__)
#define calloc(count, size)                                                    \
  mem_debug_calloc((count), (size), __FILE_NAME__, __LINE__)
#define realloc(ptr, size)                                                     \
  mem_debug_realloc((ptr), (size), __FILE_NAME__, __LINE__)
#define free(ptr) mem_debug_free((ptr), __FILE_NAME__, __LINE__)
#else
#define mem_debug_check_all() ((void)0)
#define mem_debug_report() ((void)0)
#endif
