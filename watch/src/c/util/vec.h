#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "base.h"

void *_vec_grow(void *data, size_t *cap, size_t item_size, size_t min_cap);

#define VEC_NO_DTOR(item) ((void)(item))

#define VEC_DECLARE(VecName, method_prefix, T)                                 \
  typedef struct VecName VecName;                                              \
                                                                               \
  void method_prefix##_destroy(VecName *v);                                    \
  VecName *method_prefix##_create(size_t initialCap)                           \
      SDK_OWNED_BY(method_prefix##_destroy);                                   \
  size_t method_prefix##_len(const VecName *v);                                \
  T *method_prefix##_get(VecName *v, size_t i);                                \
  const T *method_prefix##_cget(const VecName *v, size_t i);                   \
  bool method_prefix##_reserve(VecName *v, size_t cap);                        \
  T *method_prefix##_push(VecName *v);                                         \
  bool method_prefix##_remove(VecName *v, size_t i);                           \
  void method_prefix##_clear(VecName *v);

#define VEC_DEFINE(VecName, method_prefix, T, item_dtor)                       \
  struct VecName {                                                             \
    T *data;                                                                   \
    size_t len;                                                                \
    size_t cap;                                                                \
  };                                                                           \
                                                                               \
  VecName *method_prefix##_create(size_t initialCap) {                         \
    AUTO_FREE VecName *vector = calloc(1, sizeof(VecName));                    \
    if (!vector) {                                                             \
      return NULL;                                                             \
    }                                                                          \
    if (!method_prefix##_reserve(vector, initialCap)) {                        \
      return NULL;                                                             \
    }                                                                          \
    return TAKE(vector);                                                       \
  }                                                                            \
                                                                               \
  void method_prefix##_destroy(VecName *v) {                                   \
    method_prefix##_clear(v);                                                  \
    free(v->data);                                                             \
    free(v);                                                                   \
  }                                                                            \
                                                                               \
  size_t method_prefix##_len(const VecName *v) {                               \
    return v->len;                                                             \
  }                                                                            \
                                                                               \
  T *method_prefix##_get(VecName *v, size_t i) {                               \
    return i < v->len ? &v->data[i] : NULL;                                    \
  }                                                                            \
                                                                               \
  const T *method_prefix##_cget(const VecName *v, size_t i) {                  \
    return i < v->len ? &v->data[i] : NULL;                                    \
  }                                                                            \
                                                                               \
  bool method_prefix##_reserve(VecName *v, size_t cap) {                       \
    if (cap <= v->cap) {                                                       \
      return true;                                                             \
    }                                                                          \
    T *data = _vec_grow(v->data, &v->cap, sizeof(T), cap);                     \
    if (data == NULL) {                                                        \
      return false;                                                            \
    }                                                                          \
    v->data = data;                                                            \
    return true;                                                               \
  }                                                                            \
                                                                               \
  T *method_prefix##_push(VecName *v) {                                        \
    if (v->len == SIZE_MAX || !method_prefix##_reserve(v, v->len + 1)) {       \
      return NULL;                                                             \
    }                                                                          \
    T *item = &v->data[v->len++];                                              \
    memset(item, 0, sizeof(T));                                                \
    return item;                                                               \
  }                                                                            \
                                                                               \
  bool method_prefix##_remove(VecName *v, size_t i) {                          \
    if (i >= v->len) {                                                         \
      return false;                                                            \
    }                                                                          \
    item_dtor(&v->data[i]);                                                    \
    memmove(&v->data[i], &v->data[i + 1], (v->len - i - 1) * sizeof(T));       \
    v->len--;                                                                  \
    return true;                                                               \
  }                                                                            \
                                                                               \
  void method_prefix##_clear(VecName *v) {                                     \
    for (size_t i = 0; i < v->len; i++) {                                      \
      item_dtor(&v->data[i]);                                                  \
    }                                                                          \
    v->len = 0;                                                                \
  }
