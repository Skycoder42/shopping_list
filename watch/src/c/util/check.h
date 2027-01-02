#pragma once

#include <pebble.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "memory.h"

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
