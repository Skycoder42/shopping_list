#ifdef MEM_DEBUG
#include "mem_debug.h"

#include "check.h"

// The analyzer cannot follow blocks into the tracking list and reports false
// leaks here. Only this file: everywhere else, leaks of mem_debug_malloc()
// blocks are still reported.
#pragma GCC diagnostic ignored "-Wanalyzer-malloc-leak"

// This file calls the real allocator.
#undef malloc
#undef calloc
#undef realloc
#undef free

#define MEM_GUARD 0xC0FFEE42u
#define MEM_POISON 0xDD

typedef struct MemBlock {
  struct MemBlock *prev;
  struct MemBlock *next;
  const char *file;
  size_t size;
  int line;
  uint32_t guard;
} MemBlock;

// Keeps the user pointer as aligned as the one malloc returned.
_Static_assert(sizeof(MemBlock) % 8 == 0,
               "MemBlock must keep 8-byte alignment");

static MemBlock *s_head;
static size_t s_current;
static size_t s_peak;
static size_t s_total_allocs;

static char *prv_user(MemBlock *block) {
  return (char *)(block + 1);
}

static void prv_write_tail(MemBlock *block) {
  uint32_t guard = MEM_GUARD;
  memcpy(prv_user(block) + block->size, &guard, sizeof guard);
}

static bool prv_tail_ok(MemBlock *block) {
  uint32_t guard;
  memcpy(&guard, prv_user(block) + block->size, sizeof guard);
  return guard == MEM_GUARD;
}

static MemBlock *prv_block_of(void *ptr, const char *file, int line) {
  MemBlock *block = (MemBlock *)ptr - 1;
  if (block->guard != MEM_GUARD) {
    PANIC("unknown or corrupted block %p at %s:%d", ptr, file, line);
  }
  if (!prv_tail_ok(block)) {
    PANIC("overflow past %u B block from %s:%d, found at %s:%d",
          (unsigned)block->size, block->file, block->line, file, line);
  }
  return block;
}

void *mem_debug_malloc(size_t size, const char *file, int line) {
  if (size > SIZE_MAX - sizeof(MemBlock) - sizeof(uint32_t)) {
    return NULL;
  }
  MemBlock *block = malloc(sizeof(MemBlock) + size + sizeof(uint32_t));
  if (block == NULL) {
    LOG_E("out of memory: %u B at %s:%d", (unsigned)size, file, line);
    return NULL;
  }
  *block = (MemBlock){.next = s_head,
                      .file = file,
                      .size = size,
                      .line = line,
                      .guard = MEM_GUARD};
  if (s_head != NULL) {
    s_head->prev = block;
  }
  s_head = block;
  prv_write_tail(block);

  s_current += size;
  s_total_allocs++;
  if (s_current > s_peak) {
    s_peak = s_current;
  }
  return prv_user(block);
}

void *mem_debug_calloc(size_t count, size_t size, const char *file, int line) {
  size_t bytes;
  if (__builtin_mul_overflow(count, size, &bytes)) {
    return NULL;
  }
  void *ptr = mem_debug_malloc(bytes, file, line);
  if (ptr != NULL) {
    memset(ptr, 0, bytes);
  }
  return ptr;
}

void mem_debug_free(void *ptr, const char *file, int line) {
  if (ptr == NULL) {
    return;
  }
  MemBlock *block = prv_block_of(ptr, file, line);
  if (block->prev != NULL) {
    block->prev->next = block->next;
  } else {
    s_head = block->next;
  }
  if (block->next != NULL) {
    block->next->prev = block->prev;
  }
  s_current -= block->size;
  // Poison: a later read of this memory shows 0xDD bytes instead of plausible
  // old data.
  memset(prv_user(block), MEM_POISON, block->size);
  block->guard = 0;
  free(block);
}

void *mem_debug_realloc(void *ptr, size_t size, const char *file, int line) {
  if (ptr == NULL) {
    return mem_debug_malloc(size, file, line);
  }
  if (size == 0) {
    mem_debug_free(ptr, file, line);
    return NULL;
  }
  MemBlock *old = prv_block_of(ptr, file, line);
  // Always move: pointers that were kept across a realloc now point to poisoned
  // memory.
  void *moved = mem_debug_malloc(size, file, line);
  if (moved == NULL) {
    return NULL;
  }
  memcpy(moved, ptr, old->size < size ? old->size : size);
  mem_debug_free(ptr, file, line);
  return moved;
}

void mem_debug_check_all(void) {
  for (MemBlock *block = s_head; block != NULL; block = block->next) {
    prv_block_of(prv_user(block), __FILE_NAME__, __LINE__);
  }
}

void mem_debug_report(void) {
  unsigned leaks = 0;
  for (MemBlock *block = s_head; block != NULL; block = block->next) {
    leaks++;
    LOG_E("LEAK %u B from %s:%d%s", (unsigned)block->size, block->file,
          block->line, prv_tail_ok(block) ? "" : " (OVERFLOWED)");
  }
  LOG_I("MEM_DEBUG: %u leaks, %u B still allocated, peak %u B, %u allocations",
        leaks, (unsigned)s_current, (unsigned)s_peak, (unsigned)s_total_allocs);
}
#endif
