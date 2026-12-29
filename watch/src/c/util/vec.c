#include "vec.h"
#include <stdlib.h>

void *_vec_grow(void *data, uint16_t *cap, size_t item_size, uint16_t min_cap) {
  // Grow by 1.5x, at least 4 items: less waste than doubling on a 128 KB heap.
  size_t new_cap = *cap < 4 ? 4 : *cap + *cap / 2;
  if (new_cap < min_cap) {
    new_cap = min_cap;
  }
  if (new_cap > UINT16_MAX) {
    new_cap = UINT16_MAX;
  }

  size_t bytes;
  if (__builtin_mul_overflow(new_cap, item_size, &bytes)) {
    return NULL;
  }
  void *grown = data ? realloc(data, bytes) : malloc(bytes);
  if (grown == NULL) {
    LOG_E("vec: out of memory growing to %u B", (unsigned)bytes);
    return NULL;
  }
  *cap = (uint16_t)new_cap;
  return grown;
}
