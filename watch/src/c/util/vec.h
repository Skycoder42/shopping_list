#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "base.h"

void *_vec_grow(void *data, uint16_t *cap, size_t item_size, uint16_t min_cap);

#define VEC_NO_DTOR(item) ((void)(item))

#define VEC_DECLARE(T, method_prefix)                                          \
  typedef struct T##Vector T##Vector;                                          \
                                                                               \
  void method_prefix##_destroy(T##Vector *v);                                  \
  T##Vector *method_prefix##_create(uint16_t initialCap)                       \
      SDK_OWNED_BY(method_prefix##_destroy);                                   \
  uint16_t method_prefix##_len(const T##Vector *v);                            \
  T *method_prefix##_get(T##Vector *v, uint16_t i);                            \
  const T *method_prefix##_cget(const T##Vector *v, uint16_t i);               \
  bool method_prefix##_reserve(T##Vector *v, uint16_t cap);                    \
  T *method_prefix##_push(T##Vector *v);                                       \
  bool method_prefix##_remove(T##Vector *v, uint16_t i);                       \
  void method_prefix##_clear(T##Vector *v);                                    \
  DEFINE_AUTO_DESTROY(T##Vector, method_prefix##_destroy)

#define VEC_DEFINE(T, method_prefix, item_dtor)                                \
  struct T##Vector {                                                           \
    T *data;                                                                   \
    uint16_t len;                                                              \
    uint16_t cap;                                                              \
  };                                                                           \
                                                                               \
  T##Vector *method_prefix##_create(uint16_t initialCap) {                     \
    AUTO_FREE T##Vector *vector = calloc(1, sizeof(T##Vector));                \
    if (!vector) {                                                             \
      return NULL;                                                             \
    }                                                                          \
    if (!method_prefix##_reserve(vector, initialCap)) {                        \
      return NULL;                                                             \
    }                                                                          \
    return TAKE(vector);                                                       \
  }                                                                            \
                                                                               \
  void method_prefix##_destroy(T##Vector *v) {                                 \
    method_prefix##_clear(v);                                                  \
    free(v->data);                                                             \
    free(v);                                                                   \
  }                                                                            \
                                                                               \
  uint16_t method_prefix##_len(const T##Vector *v) {                           \
    return v->len;                                                             \
  }                                                                            \
                                                                               \
  T *method_prefix##_get(T##Vector *v, uint16_t i) {                           \
    return i < v->len ? &v->data[i] : NULL;                                    \
  }                                                                            \
                                                                               \
  const T *method_prefix##_cget(const T##Vector *v, uint16_t i) {              \
    return i < v->len ? &v->data[i] : NULL;                                    \
  }                                                                            \
                                                                               \
  bool method_prefix##_reserve(T##Vector *v, uint16_t cap) {                   \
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
  T *method_prefix##_push(T##Vector *v) {                                      \
    if (v->len == UINT16_MAX ||                                                \
        !method_prefix##_reserve(v, (uint16_t)(v->len + 1))) {                 \
      return NULL;                                                             \
    }                                                                          \
    T *item = &v->data[v->len++];                                              \
    memset(item, 0, sizeof(T));                                                \
    return item;                                                               \
  }                                                                            \
                                                                               \
  bool method_prefix##_remove(T##Vector *v, uint16_t i) {                      \
    if (i >= v->len) {                                                         \
      return false;                                                            \
    }                                                                          \
    item_dtor(&v->data[i]);                                                    \
    memmove(&v->data[i], &v->data[i + 1],                                      \
            (size_t)(v->len - i - 1) * sizeof(T));                             \
    v->len--;                                                                  \
    return true;                                                               \
  }                                                                            \
                                                                               \
  void method_prefix##_clear(T##Vector *v) {                                   \
    for (uint16_t i = 0; i < v->len; i++) {                                    \
      item_dtor(&v->data[i]);                                                  \
    }                                                                          \
    v->len = 0;                                                                \
  }
