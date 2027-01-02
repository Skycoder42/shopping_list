#pragma once

#include <stdlib.h>
#include <string.h>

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

// Registers auto cleanup functions for create/destroy style APIs.
#define DEFINE_AUTO_DESTROY(T, fn)                                             \
  static inline void _auto_cleanup_##T(T **pp) {                               \
    if (*pp != NULL) {                                                         \
      fn(*pp);                                                                 \
    }                                                                          \
  }

// Same but for handles (pointers to pointers).
#define DEFINE_AUTO_DESTROY_HANDLE(T, fn)                                      \
  static inline void _auto_cleanup_##T(T *p) {                                 \
    if (*p != NULL) {                                                          \
      fn(*p);                                                                  \
    }                                                                          \
  }

// Same but for value types on the stack that need cleanup
#define DEFINE_AUTO_RELEASE(T, fn)                                             \
  static inline void _auto_cleanup_##T(T *p) {                                 \
    fn(p);                                                                     \
  }

#define _AUTO_CLEANUP(T) __attribute__((cleanup(_auto_cleanup_##T)))

// ensures the variable is cleaned up when it goes out of scope
#define SCOPED(T) _AUTO_CLEANUP(T) T

// `AUTO_FREE char *buf = NULL;` frees buf when it goes out of scope.
static inline void _auto_free(void *pp) {
  void *p;
  memcpy(&p, pp, sizeof p);
  free(p);
}
#define AUTO_FREE __attribute__((cleanup(_auto_free)))
