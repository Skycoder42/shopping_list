#pragma once

#include <pebble.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define LOG_E(fmt, ...) APP_LOG(APP_LOG_LEVEL_ERROR, fmt, ##__VA_ARGS__)
#define LOG_W(fmt, ...) APP_LOG(APP_LOG_LEVEL_WARNING, fmt, ##__VA_ARGS__)
#define LOG_I(fmt, ...) APP_LOG(APP_LOG_LEVEL_INFO, fmt, ##__VA_ARGS__)

#define PANIC(fmt, ...)                                                        \
  do {                                                                         \
    LOG_E("PANIC: " fmt, ##__VA_ARGS__);                                       \
    __builtin_trap();                                                          \
  } while (0)

#define ASSERT(cond)                                                           \
  do {                                                                         \
    if (__builtin_expect(!(cond), 0)) {                                        \
      PANIC("ASSERT(%s)", #cond);                                              \
    }                                                                          \
  } while (0)

// Number of elements of an array. Fails to compile when given a pointer.
#define ARRAY_LEN(a)                                                           \
  (sizeof(a) / sizeof((a)[0]) +                                                \
   0 * sizeof(char[1 - 2 * __builtin_types_compatible_p(                       \
                               __typeof__(a), __typeof__(&(a)[0]))]))

// Destroy an owned object and set the pointer to NULL
#define DESTROY(fn, p)                                                         \
  do {                                                                         \
    if ((p) != NULL) {                                                         \
      fn(p);                                                                   \
      (p) = NULL;                                                              \
    }                                                                          \
  } while (0)

// Move ownership out of a variable: returns the pointer and sets the variable
// to NULL.
#define TAKE(p)                                                                \
  ({                                                                           \
    __typeof__(p) take_tmp_ = (p);                                             \
    (p) = NULL;                                                                \
    take_tmp_;                                                                 \
  })

// `AUTO_FREE char *buf = NULL;` frees buf when it goes out of scope.
static inline void auto_free_(void *pp) {
  void *p;
  memcpy(&p, pp, sizeof p);
  free(p);
}
#define AUTO_FREE __attribute__((cleanup(auto_free_)))

// Use instead of strdup: newlib's strdup allocates from newlib's own heap, not
// from the app heap that free() uses, and fails to link (undefined `_sbrk`).
static inline char *str_dup(const char *str) {
  size_t size = strlen(str) + 1;
  char *copy = malloc(size);
  if (copy) {
    memcpy(copy, str, size);
  }
  return copy;
}

// DEFINE_AUTO_DESTROY(MyLayer, my_layer_destroy) once, then
// `AUTO_VAR(MyLayer) layer = my_layer_create(...);`
// SDK types are already defined in sdk_owned.gen.h.
#define DEFINE_AUTO_DESTROY(T, fn)                                             \
  static inline void auto_destroy_##T##_(T **pp) {                             \
    if (*pp != NULL) {                                                         \
      fn(*pp);                                                                 \
    }                                                                          \
  }
// For types that are already a pointer, e.g. GFont. AUTO_VAR would add a `*`,
// so use `AUTO_DESTROY(GFont) GFont font = fonts_load_custom_font(...);`
#define DEFINE_AUTO_DESTROY_HANDLE(T, fn)                                      \
  static inline void auto_destroy_##T##_(T *p) {                               \
    if (*p != NULL) {                                                          \
      fn(*p);                                                                  \
    }                                                                          \
  }
#define AUTO_DESTROY(T) __attribute__((cleanup(auto_destroy_##T##_)))

#define AUTO_VAR(T) AUTO_DESTROY(T) T *

#define DEFINE_AUTO_RELEASE(T, fn)                                             \
  static inline void auto_release_##T##_(T *p) {                               \
    fn(p);                                                                     \
  }

#define AUTO_RELEASE(T) __attribute__((cleanup(auto_release_##T##_)))

#define AUTO_VALUE(T) AUTO_RELEASE(T) T

#define DECLARE_INITIALIZERS(T, prefix, ...)                                   \
  typedef T T##Init;                                                           \
  static inline T##Init *_##prefix##_alloc(__VA_ARGS__);                       \
  static inline void _##prefix##_free(T##Init *p);                             \
  DEFINE_AUTO_DESTROY(T##Init, _##prefix##_free)

// Explicit, saturating conversions
static inline uint16_t clamp_u16(int32_t v) {
  if (v < 0) {
    return 0;
  }
  if (v > UINT16_MAX) {
    return UINT16_MAX;
  }
  return (uint16_t)v;
}
