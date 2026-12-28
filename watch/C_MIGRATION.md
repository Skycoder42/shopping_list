# C migration guide for the watch app

*Date: 2026-12-28 · Scope: `watch/` (emery, SDK 4.44, GCC 14.2) · Based on `C_VS_CPP_REPORT.md`*

This guide is the plan for porting `watch/src/c` from C++ back to C by hand. It contains:

1. [Build modes](#1-build-modes): when to use `--analyze`, `--sanitize`, `--debug`.
2. [Third-party libraries](#2-third-party-libraries-vector-and-string): the best vector and string candidates, and why the guide does not use them.
3. [Helper kit setup](#3-helper-kit-setup): wscript additions, `base.h`, `ASSERT`, `DESTROY`, `TAKE`, `__attribute__((cleanup))`, SDK attributes, `MEM_DEBUG`, stack protector, host tests.
4. [Custom vector](#4-custom-vector)
5. [Custom strings](#5-custom-strings)
6. [Rules that make it safe](#6-rules-that-make-it-safe)
7. [What catches what](#7-what-catches-what-measured)
8. [For AI agents: validating the finished port](#8-for-ai-agents-validating-the-finished-port)

**How the code in this guide was checked.** Every code block below was compiled in a throwaway copy of the project with the committed wscript (`9206cf7`) plus the additions from §3.1. It builds without warnings in all modes (normal, `--analyze`, `--sanitize`, `--sanitize --analyze`, `--stack-protector`). The pure modules (vector, strings, `MEM_DEBUG`) pass host tests under ASan and UBSan. **Nothing was run on the emulator or a watch**: the emulator could not start in the sandbox used to write this guide. §8.4 lists what still needs a first run.

Suggested file layout after the port:

```
watch/src/c/
  main.c
  util/base.h         include first in every .c file
  util/check.h        ASSERT, PANIC, DESTROY, TAKE, AUTO_FREE, ARRAY_LEN, clamp_u16
  util/sdk_attrs.h    create/destroy pairing + APP_LOG format checking
  util/mem_debug.h/.c leak and overflow tracker (MEM_DEBUG builds only)
  util/vec.h/.c       typed vector
  util/str.h/.c       owned strings + StrBuf
  util/stack_guard.c  only if you enable --stack-protector
  model/...           list store, AppMessage handling (no UI)
  ui/...              windows
watch/test/host/      host tests (not compiled into the app)
```

---

## 1. Build modes

`pebble build` runs `waf configure` on every call, so the flags of the previous build never carry over.

| Mode | Command | What it adds | Install it? |
|---|---|---|---|
| Normal | `pebble build` | All warnings as errors, zeroed locals | yes (release) |
| Analyzer | `pebble build -- --analyze` | GCC static analyzer. No zeroed locals, so the analyzer can see uninitialized reads | **never**: build only |
| Sanitizer | `pebble build -- --sanitize` | UBSan in trap mode + `MEM_DEBUG` (after §3.1) | yes (development) |
| Debug | `pebble build --debug` | `-O0 -DPBL_DEBUG` (from the pebble tool) | yes, for stepping in GDB |
| Stack protector | `pebble build -- --stack-protector` | `-fstack-protector-strong` (after §3.1 and §3.6) | yes |

Options after `--` can be combined: `pebble build --debug -- --sanitize`.

Recommended routine:

| When | Command |
|---|---|
| Developing / emulator | `pebble build -- --sanitize` (add `--debug` for GDB) |
| Before commit / CI | `pebble build -- --analyze`, then `pebble build -- --sanitize` + emulator smoke test (§6, rule 9) + host tests (§3.7) |
| Release | `pebble build`, or `pebble build -- --sanitize` if you want the runtime checks in release |

Notes:

- **`--analyze` and `--sanitize` together work**, but run them separately: the analyzer should see the plain code, and the sanitizer build is the one you install.
- **`--sanitize` in release** is a valid choice. UBSan in trap mode needs no runtime library: undefined behavior crashes the app at the faulting line instead of continuing with corrupted memory. It costs a bit of code size (+148 B on a small test app, grows with the code). `MEM_DEBUG` adds 28 B per allocation and more code, so if you ship sanitizer builds, consider splitting `MEM_DEBUG` into its own option.
- **Crash addresses:** keep `build/emery/pebble-app.elf` of every build you install. `arm-none-eabi-addr2line -e pebble-app.elf <pc>` turns the address from a crash log into a file and line.
- **`RELEASE` is always defined.** `pebble build --debug` only adds `-O0 -DPBL_DEBUG`. It does not pass waf's `--debug`, so the SDK's `RELEASE` define stays. Use `PBL_DEBUG` to detect debug builds.

---

## 2. Third-party libraries: vector and string

All candidates were compiled with the committed wscript flags. **Verdict: use none of them; write the small kit in §4 and §5.** The table explains why. If you still want a library, these are the best candidates.

### Vector: [rxi/vec](https://github.com/rxi/vec) (MIT, `vec.h` + `vec.c`)

The best of the measured options. kvec, c-vector and stb_ds crash on out-of-memory; rxi/vec does not.

Caveats, all checked in the source:

1. **`vec_push` and `vec_insert` always return 0.** The macro is `( expand ? -1 : (push, 0), 0 )`: the trailing `, 0` discards the error. On out-of-memory the element is silently dropped, and you cannot detect it.
2. **Strict aliasing:** `vec_unpack_` passes `(char **)&v->data` for any element type. That is undefined behavior, and the same bug class the report found in its own first kit.
3. **`int` lengths:** `vec.c` fails `-Wsign-conversion` in 6 places. You need `#pragma GCC diagnostic ignored "-Wsign-conversion"` at the top of `vec.c` and around the `#include` (see below).
4. **No bounds checks:** `vec_pop`, `vec_first`, `vec_last` and `v.data[i]` are unchecked.
5. **`vec_sort` uses `qsort`**, which adds about 1.5 KB.
6. Unmaintained since 2014 or so.

### String: [klib `kstring.h`](https://github.com/attractivechaos/klib/blob/master/kstring.h) (MIT, header part only)

Small, and the header part needs no `vsnprintf`. `ksprintf` is in `kstring.c` and needs `vsnprintf`, which the SDK does not have.

Caveats:

1. **Heap overflow after out-of-memory.** `kputsn`, `kputw` and friends raise the capacity field `s->m` *before* `realloc`. If `realloc` fails, `m` stays raised, and the next append writes past the old buffer or through NULL. The GCC analyzer reports exactly this (`dereference of NULL` in `kputw`) as soon as the header is used.
2. 22 `-Wconversion`/`-Wsign-conversion` errors in the header (`int` lengths mixed with `size_t`). Include it inside `#pragma GCC diagnostic push/ignored/pop`.
3. Growable heap strings are not what this app needs (§5).

### Others

| Library | Why not |
|---|---|
| [stb_ds](https://github.com/nothings/stb/blob/master/stb_ds.h) | Crashes on out-of-memory, larger, hash map code you do not need |
| [kvec](https://github.com/attractivechaos/klib/blob/master/kvec.h) | `realloc` result assigned unchecked: NULL dereference on out-of-memory |
| [c-vector](https://github.com/eteran/c-vector) | `assert` on out-of-memory; `<assert.h>` does not exist on Pebble |
| [sds](https://github.com/antirez/sds) | Needs `<assert.h>`, `<ctype.h>` and `vsnprintf` (none available); ~972 B |
| [stb_sprintf](https://github.com/nothings/stb/blob/master/stb_sprintf.h) | ~12 KB |

If you include any third-party header, wrap it so its warnings do not hide yours:

```c
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wsign-conversion"
#include "third_party/vec.h"
#pragma GCC diagnostic pop
```

---

## 3. Helper kit setup

### 3.1 wscript additions

These four changes go into `configure_c()` and `options()` of the committed wscript. They need the files from §3.2–§3.6 to exist, which is why they are not in the wscript yet.

```diff
@@ -93,7 +93,9 @@
     ctx.add_option('--analyze', action='store_true', default=False,
                    help='Run the GCC static analyzer (-fanalyzer) during the build')
     ctx.add_option('--sanitize', action='store_true', default=False,
-                   help='Build with UndefinedBehaviorSanitizer in trap mode')
+                   help='Build with UndefinedBehaviorSanitizer in trap mode and MEM_DEBUG')
+    ctx.add_option('--stack-protector', action='store_true', default=False,
+                   help='Build with -fstack-protector-strong')
 
 
 def configure_c(ctx):
@@ -104,6 +106,10 @@
         replaced = {'-std=c99': C_STANDARD, '-fcommon': '-fno-common'}
         env.CFLAGS = [replaced.get(flag, flag) for flag in env.CFLAGS]
         env.append_value('CFLAGS', C_WARNINGS + C_ERRORS + C_HARDENING)
+        # `#include "util/base.h"` from any directory below src/c
+        env.append_value('INCLUDES', [ctx.path.find_dir('src/c').abspath()])
+        # Every file sees the MEM_DEBUG malloc/free macros, even if it forgets the include
+        env.append_value('CFLAGS', ['-include', ctx.path.find_node('src/c/util/mem_debug.h').abspath()])
 
         if ctx.options.analyze:
             ctx.msg('Static analyzer ({})'.format(platform), 'enabled', color='CYAN')
@@ -114,6 +120,10 @@
         if ctx.options.sanitize:
             ctx.msg('UB sanitizer ({})'.format(platform), 'enabled', color='CYAN')
             env.append_value('CFLAGS', SANITIZER_FLAGS)
+            env.append_value('DEFINES', ['MEM_DEBUG'])
+
+        if ctx.options.stack_protector:
+            env.append_value('CFLAGS', ['-fstack-protector-strong'])
 
 
 def configure(ctx):
```

Why each one:

- **`INCLUDES` += `src/c`**: `#include "util/base.h"` works from every subdirectory, without `../`.
- **`-include util/mem_debug.h`**: forces the `MEM_DEBUG` macros into every file, even one that forgets the include. The report's first kit silently missed leaks in other files for exactly that reason. Only `mem_debug.h` is force-included: force-including `pebble.h` breaks the SDK's generated `resource_ids.auto.c` (tested).
- **`MEM_DEBUG` with `--sanitize`**: one "checked build" for development.
- **`--stack-protector`**: opt-in, see §3.6.

### 3.2 `util/base.h`: the one include

Every `.c` file includes `"util/base.h"` first, never `<pebble.h>` directly. This guarantees that the SDK attributes (§3.4) are active everywhere.

```c
#pragma once
// Include this first in every app source file instead of <pebble.h>.
#include <pebble.h>

#include "check.h"
#include "mem_debug.h"
#include "sdk_attrs.h"
```

### 3.3 `util/check.h`: ASSERT, DESTROY, TAKE, cleanup

```c
#pragma once
// Assertions, ownership helpers and logging. Usable on the watch and in host tests.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef HOST_TEST
#include <stdio.h>
#define LOG_E(fmt, ...) fprintf(stderr, "E %s:%d " fmt "\n", __FILE_NAME__, __LINE__, ##__VA_ARGS__)
#define LOG_I(fmt, ...) fprintf(stderr, "I %s:%d " fmt "\n", __FILE_NAME__, __LINE__, ##__VA_ARGS__)
#else
#include <pebble.h>
#define LOG_E(fmt, ...) APP_LOG(APP_LOG_LEVEL_ERROR, fmt, ##__VA_ARGS__)
#define LOG_I(fmt, ...) APP_LOG(APP_LOG_LEVEL_INFO, fmt, ##__VA_ARGS__)
#endif

// Log and crash. __builtin_trap() is an undefined instruction: the firmware reports
// the crash with the program counter, and the analyzer knows it does not return.
#define PANIC(fmt, ...)                         \
  do {                                          \
    LOG_E("PANIC: " fmt, ##__VA_ARGS__);        \
    __builtin_trap();                           \
  } while (0)

// Always active, also in release builds.
#define ASSERT(cond)                            \
  do {                                          \
    if (__builtin_expect(!(cond), 0)) {         \
      PANIC("ASSERT(%s)", #cond);               \
    }                                           \
  } while (0)

// Number of elements of an array. Fails to compile when given a pointer.
#define ARRAY_LEN(a)                                                    \
  (sizeof(a) / sizeof((a)[0]) +                                         \
   0 * sizeof(char[1 - 2 * __builtin_types_compatible_p(__typeof__(a), \
                                                        __typeof__(&(a)[0]))]))

// Destroy an owned object and set the pointer to NULL. Does nothing if it is already NULL.
#define DESTROY(fn, p)                          \
  do {                                          \
    if ((p) != NULL) {                          \
      fn(p);                                    \
      (p) = NULL;                               \
    }                                           \
  } while (0)

// Move ownership out of a variable: returns the pointer and sets the variable to NULL.
#define TAKE(p)                                 \
  ({                                            \
    __typeof__(p) take_tmp_ = (p);              \
    (p) = NULL;                                 \
    take_tmp_;                                  \
  })

// `AUTO_FREE char *buf = NULL;` frees buf when it goes out of scope.
// memcpy instead of `*(void **)pp`: reading a `char *` through a `void **` breaks strict aliasing.
static inline void auto_free_(void *pp) {
  void *p;
  memcpy(&p, pp, sizeof p);
  free(p);
}
#define AUTO_FREE __attribute__((cleanup(auto_free_)))

// DEFINE_AUTO_DESTROY(TextLayer, text_layer_destroy) once, then
// `AUTO_DESTROY(text_layer_destroy) TextLayer *layer = text_layer_create(...);`
#define DEFINE_AUTO_DESTROY(T, fn)              \
  static inline void auto_##fn##_(T **pp) {     \
    if (*pp != NULL) {                          \
      fn(*pp);                                  \
    }                                           \
  }
#define AUTO_DESTROY(fn) __attribute__((cleanup(auto_##fn##_)))

// Explicit, saturating conversions for values from outside (phone, persist storage).
static inline uint16_t clamp_u16(int32_t v) {
  if (v < 0) {
    return 0;
  }
  if (v > UINT16_MAX) {
    return UINT16_MAX;
  }
  return (uint16_t)v;
}
```

**`ASSERT(cond)` / `PANIC(fmt, ...)`**

- Pebble has no `<assert.h>`, `abort()` or `exit()`. `__builtin_trap()` emits an undefined instruction (`udf`). The firmware logs the crash, and the analyzer knows the code after it is unreachable.
- `ASSERT` stays active in release builds. Use it for "this cannot happen" conditions where continuing would corrupt state. Do **not** use it for things that can legitimately fail (out-of-memory, bad data from the phone): handle those.
- `_Static_assert(cond, "msg")` for compile-time checks (sizes, enum counts).

**`DESTROY(fn, p)`**

- Calls `fn(p)` and sets `p` to NULL. Does nothing if `p` is already NULL, so a second `DESTROY` is harmless and a later use is a clean NULL crash instead of a use-after-free.
- Works for SDK objects (`DESTROY(text_layer_destroy, s_title)`) and heap memory (`DESTROY(free, list->name)`).
- Use it for **every** destroy and free, except where the pointer goes out of scope on the next line anyway.

**`TAKE(p)`**: moves ownership out of a variable: returns the pointer and sets the variable to NULL. Use it to hand an `AUTO_FREE`/`AUTO_DESTROY` variable to a new owner, so the cleanup does not free it (example in §5.3).

**`__attribute__((cleanup))`: `AUTO_FREE` and `AUTO_DESTROY(fn)`**

GCC calls the cleanup function with a pointer to the variable when the variable leaves its scope, on every path: `return`, `break`, end of block. GCC 14.2 supports it, and the analyzer understands it (no false positives in the tests).

```c
// Once per SDK type you want to use it with, e.g. in base.h:
DEFINE_AUTO_DESTROY(TextLayer, text_layer_destroy)

TextLayer *make_title(GRect frame, bool fail) {
  AUTO_DESTROY(text_layer_destroy) TextLayer *title = text_layer_create(frame);
  if (title == NULL || fail) {
    return NULL;           // title is destroyed automatically
  }
  text_layer_set_text(title, "Lists");
  return TAKE(title);      // ownership goes to the caller, nothing is destroyed
}
```

Rules for cleanup variables:

1. **Always initialize at the declaration** (`= NULL` or the create call).
2. **Declare them at the top of the function, before any `goto` or early `return`.** A `goto` that jumps over the declaration is *not* a compile error in C. The cleanup then runs on an uninitialized pointer. Tested: the normal build catches it (`-Wmaybe-uninitialized`), a `--debug` (`-O0`) build is silent, and `--analyze` catches it in both.
3. **Leave the scope only through `TAKE`** when the object should live on.
4. **Use them only for function-local objects** (temporary buffers, objects that are built and then handed over). Window members use `load`/`unload` + `DESTROY`, not cleanup.
5. `AUTO_FREE` uses `memcpy` to read the pointer. `free(*(void **)pp)` would read a `char *` through a `void **`, which breaks strict aliasing. That was bug 3 of the report's first kit.

**`ARRAY_LEN(a)`**: like the SDK's `ARRAY_LENGTH`, but a pointer argument is a compile error. `sizeof` on a pointer that used to be an array is a classic C bug.

**`clamp_u16(v)`**: explicit saturating conversion for numbers from outside. `-Wconversion` forces a decision at every narrowing; a cast silences it without deciding. Add `clamp_u8`, `clamp_i16` etc. as needed, in the same style.

### 3.4 `util/sdk_attrs.h`: SDK create/destroy pairing and APP_LOG checks

```c
#pragma once
// Redeclares SDK functions with attributes the SDK header lacks. Adding attributes in a
// redeclaration is allowed; the signatures must match pebble.h exactly.
#include <pebble.h>

// Pairs each create function with its destroy function. Gives:
// - -fanalyzer: leak / double destroy / use after destroy for SDK objects in local variables
// - -Wmismatched-dealloc: free() or the wrong destroy function on an SDK object
// `__malloc__` instead of `malloc`, so the MEM_DEBUG macro `malloc(size)` cannot clash.
#define SDK_OWNED_BY(destroy) __attribute__((__malloc__(destroy, 1)))

Window *window_create(void) SDK_OWNED_BY(window_destroy);
Layer *layer_create(GRect frame) SDK_OWNED_BY(layer_destroy);
Layer *layer_create_with_data(GRect frame, size_t data_size) SDK_OWNED_BY(layer_destroy);
TextLayer *text_layer_create(GRect frame) SDK_OWNED_BY(text_layer_destroy);
MenuLayer *menu_layer_create(GRect frame) SDK_OWNED_BY(menu_layer_destroy);
ScrollLayer *scroll_layer_create(GRect frame) SDK_OWNED_BY(scroll_layer_destroy);
BitmapLayer *bitmap_layer_create(GRect frame) SDK_OWNED_BY(bitmap_layer_destroy);
StatusBarLayer *status_bar_layer_create(void) SDK_OWNED_BY(status_bar_layer_destroy);
ActionBarLayer *action_bar_layer_create(void) SDK_OWNED_BY(action_bar_layer_destroy);
ContentIndicator *content_indicator_create(void) SDK_OWNED_BY(content_indicator_destroy);
GBitmap *gbitmap_create_with_resource(uint32_t resource_id) SDK_OWNED_BY(gbitmap_destroy);
GBitmap *gbitmap_create_blank(GSize size, GBitmapFormat format) SDK_OWNED_BY(gbitmap_destroy);
GBitmap *gbitmap_create_as_sub_bitmap(const GBitmap *base_bitmap, GRect sub_rect)
    SDK_OWNED_BY(gbitmap_destroy);
GPath *gpath_create(const GPathInfo *init) SDK_OWNED_BY(gpath_destroy);
GDrawCommandImage *gdraw_command_image_create_with_resource(uint32_t resource_id)
    SDK_OWNED_BY(gdraw_command_image_destroy);
GFont fonts_load_custom_font(ResHandle handle) SDK_OWNED_BY(fonts_unload_custom_font);
// Not listed on purpose: property animations and app timers free themselves when they finish,
// so the analyzer would report false leaks.

// The SDK declares app_log() without a format attribute, so APP_LOG arguments are unchecked.
void app_log(uint8_t log_level, const char *src_filename, int src_line_number, const char *fmt,
             ...) __attribute__((format(printf, 4, 5)));
```

What it gives you (measured, §7):

- **Leak of an SDK object** in a local variable on an early-return path: analyzer error.
- **`free()` or the wrong destroy function** on an SDK object: compile error (`-Wmismatched-dealloc`) in every build.
- **Double destroy** without `DESTROY`: compile error (`-Wuse-after-free`) plus analyzer error.
- **`APP_LOG` format mismatches**: compile error. Before this redeclaration, `APP_LOG(..., "%s", some_int)` compiled silently.

Notes:

- `__malloc__(destroy, 1)` only: no plain `__malloc__`. The plain form also promises that the object contains no pointers to other objects, which is false for SDK objects.
- The redeclarations must match `pebble.h` exactly. If an SDK update changes a signature, the build fails with "conflicting types". Copy the new signature.
- Add a line whenever you use a new create function. Leave out objects that free themselves (property animations, app timers): the analyzer would report false leaks.
- **What it cannot do:** objects stored in `static` variables or struct members (all window objects) are invisible to the analyzer. For those, the firmware's `Still allocated` line at app exit is the check.

### 3.5 `MEM_DEBUG`: leak and heap-overflow tracker

The firmware tells you *that* something leaked (`Still allocated <N>B` at exit) but not *where*, and it does **not** detect heap buffer overflows at all. `MEM_DEBUG` closes both gaps for app allocations (`malloc`/`calloc`/`realloc`/`free`).

`util/mem_debug.h`:

```c
#pragma once
// Leak and heap-overflow tracker. In MEM_DEBUG builds the wscript force-includes this
// header into every file (-include), so every malloc/free in the app is tracked.
#include <stdlib.h>

#ifdef MEM_DEBUG
#include <stddef.h>

void mem_debug_free(void *ptr, const char *file, int line);
void *mem_debug_malloc(size_t size, const char *file, int line)
    __attribute__((__malloc__, __malloc__(mem_debug_free, 1), __alloc_size__(1)));
void *mem_debug_calloc(size_t count, size_t size, const char *file, int line)
    __attribute__((__malloc__, __malloc__(mem_debug_free, 1), __alloc_size__(1, 2)));
void *mem_debug_realloc(void *ptr, size_t size, const char *file, int line)
    __attribute__((__alloc_size__(2)));
// Checks the guard words of all live blocks. Crashes on corruption.
void mem_debug_check_all(void);
// Logs every block that is still allocated, plus totals. Call at the end of main().
void mem_debug_report(void);

#define malloc(size) mem_debug_malloc((size), __FILE_NAME__, __LINE__)
#define calloc(count, size) mem_debug_calloc((count), (size), __FILE_NAME__, __LINE__)
#define realloc(ptr, size) mem_debug_realloc((ptr), (size), __FILE_NAME__, __LINE__)
#define free(ptr) mem_debug_free((ptr), __FILE_NAME__, __LINE__)
#else
#define mem_debug_check_all() ((void)0)
#define mem_debug_report() ((void)0)
#endif
```

`util/mem_debug.c`:

```c
#ifdef MEM_DEBUG
#include "mem_debug.h"

#include "check.h"

// The analyzer cannot follow blocks into the tracking list and reports false leaks here.
// Only this file: everywhere else, leaks of mem_debug_malloc() blocks are still reported.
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
_Static_assert(sizeof(MemBlock) % 8 == 0, "MemBlock must keep 8-byte alignment");

static MemBlock *s_head;
static size_t s_current;
static size_t s_peak;
static size_t s_total_allocs;

static char *prv_user(MemBlock *block) { return (char *)(block + 1); }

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
    PANIC("overflow past %u B block from %s:%d, found at %s:%d", (unsigned)block->size,
          block->file, block->line, file, line);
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
  *block = (MemBlock){.next = s_head, .file = file, .size = size, .line = line, .guard = MEM_GUARD};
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
  // Poison: a later read of this memory shows 0xDD bytes instead of plausible old data.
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
  // Always move: pointers that were kept across a realloc now point to poisoned memory.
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
    LOG_E("LEAK %u B from %s:%d%s", (unsigned)block->size, block->file, block->line,
          prv_tail_ok(block) ? "" : " (OVERFLOWED)");
  }
  LOG_I("MEM_DEBUG: %u leaks, %u B still allocated, peak %u B, %u allocations", leaks,
        (unsigned)s_current, (unsigned)s_peak, (unsigned)s_total_allocs);
}
#endif
```

Design:

- **Header before each block** (24 B on ARM: list links, file, line, size, guard), **guard word after it** (4 B). The block list has no limit and needs no extra allocation. `_Static_assert` keeps the header a multiple of 8, so user pointers keep malloc's alignment.
- **Guard words are checked** on every `free`/`realloc`, in `mem_debug_check_all()` and in the report. A write of even one byte past a block crashes with both the allocation site and the detection site.
- **Freed memory is poisoned with 0xDD.** A use-after-free reads obviously wrong data instead of plausible old data.
- **`realloc` always moves the block.** Pointers kept across a `realloc` (e.g. into a vector that grew) point to poisoned memory right away, instead of only sometimes.
- **The leak report** names file and line of every leaked block. Call `mem_debug_report()` as the last line of `main()`; it is a no-op without `MEM_DEBUG`.
- The `#pragma` in `mem_debug.c` is needed only for `--sanitize --analyze` builds: the analyzer cannot follow blocks into the list and reports false leaks inside the tracker. It applies to this file only.

`main.c`:

```c
#include "util/base.h"

int main(void) {
  prv_init();
  app_event_loop();
  prv_deinit();
  mem_debug_report();  // logs "MEM_DEBUG: 0 leaks, ..." or one "LEAK" line per block
}
```

Limits:

- **SDK objects are not tracked.** The firmware allocates them internally. Use the firmware's `Still allocated` line for those.
- **Vector leaks are reported at `vec.c`**, the line of the `realloc`, not at the vector's owner. The size usually tells you which vector it is.
- **Do not combine `MEM_DEBUG` with ASan** in host tests: the guard word is inside the same allocation, so ASan cannot see a small overflow (tested with a 4-byte write past a vector). Use separate runs (§3.7).

### 3.6 Stack protector (optional)

`-fstack-protector-strong` puts a guard value before the return address in functions with local arrays, and checks it on return. It catches overflows of local buffers (e.g. a wrong `sizeof` in `snprintf`). The SDK provides neither of the two symbols it needs, so you add them:

```c
// Needed by -fstack-protector-strong. The SDK provides neither symbol.
#include "check.h"

void __stack_chk_fail(void) __attribute__((noreturn));
extern uintptr_t __stack_chk_guard;

// A fixed value: the app has no source of randomness before main(), and changing the guard
// while functions are running would trigger false alarms.
uintptr_t __stack_chk_guard = 0x595e9fbdu;

void __stack_chk_fail(void) {
  PANIC("stack overflow detected (stack protector)");
}
```

- Cost on the small test app: +260 B. It grows with the number of functions that have local arrays.
- **Not verified at runtime.** The app is position-independent (`-fPIE`), so `__stack_chk_guard` is reached through the GOT. It links, but run it once on the emulator with an intentional overflow before you rely on it (§8.4).
- `-Wstack-usage=1024` already limits frame sizes at compile time. The protector catches overflows *inside* a frame.

### 3.7 Host tests with ASan

The pure modules (vector, strings, `MEM_DEBUG`, later the AppMessage decoder) run on your PC with AddressSanitizer, which finds heap overflows the watch cannot detect.

**Do not include `pebble.h` in host tests.** Host GCC with the real `pebble.h` fails: glibc's `<time.h>` clashes with the SDK's `struct tm` and `time_t` (tested). That is why `check.h` has a `HOST_TEST` branch that logs with `fprintf`, and why the util modules include `check.h` instead of `base.h`. Keep code you want to test free of SDK types: for example, decode AppMessage values from `(const uint8_t *data, size_t length)` in a pure function, and keep the `DictionaryIterator` loop in a thin SDK-only layer.

`watch/test/host/test_util.c`:

```c
// Host tests for the helper kit. Build and run: see C_MIGRATION.md, "Host tests".
#include <stdio.h>

#include "util/check.h"
#include "util/str.h"
#include "util/vec.h"

static int s_failures;
#define EXPECT(cond)                                                   \
  do {                                                                 \
    if (!(cond)) {                                                     \
      fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      s_failures++;                                                    \
    }                                                                  \
  } while (0)

typedef struct {
  int id;
  char *name;
} Item;
static int s_disposed;
static void item_dispose(Item *item) {
  DESTROY(free, item->name);
  s_disposed++;
}
VEC_DEFINE(ItemVec, Item, item_dispose)

static void test_vec(void) {
  ItemVec v = {0};
  for (int i = 0; i < 100; i++) {
    Item *item = ItemVec_push(&v);
    EXPECT(item != NULL);
    item->id = i;
    item->name = str_dup_n("name", 64);
  }
  EXPECT(ItemVec_len(&v) == 100);
  EXPECT(ItemVec_get(&v, 99)->id == 99);
  EXPECT(ItemVec_get(&v, 100) == NULL);
  EXPECT(ItemVec_cget(&v, (size_t)-1) == NULL);
  EXPECT(ItemVec_remove(&v, 0));
  EXPECT(ItemVec_get(&v, 0)->id == 1);
  EXPECT(!ItemVec_remove(&v, 99));
  EXPECT(s_disposed == 1);
  ItemVec_free(&v);
  EXPECT(s_disposed == 100);
  EXPECT(v.data == NULL && v.len == 0 && v.cap == 0);
}

static void test_str_dup(void) {
  char *s = str_dup_n("hello", 3);
  EXPECT(strcmp(s, "hel") == 0);
  free(s);
  // "aä" is 61 C3 A4: cutting after 2 bytes must not keep half of the ä
  s = str_dup_n("a\xC3\xA4", 2);
  EXPECT(strcmp(s, "a") == 0);
  free(s);
  // Not NUL terminated within max_len: must not read past it (ASan checks this)
  char raw[4] = {'a', 'b', 'c', 'd'};
  s = str_dup_n(raw, sizeof raw);
  EXPECT(strcmp(s, "abcd") == 0);
  free(s);
  EXPECT(str_dup_n(NULL, 4) == NULL);

  char *owned = NULL;
  EXPECT(str_set(&owned, "one", 64));
  EXPECT(str_set(&owned, "two", 64));
  EXPECT(strcmp(owned, "two") == 0);
  DESTROY(free, owned);
  EXPECT(owned == NULL);
}

static void test_strbuf(void) {
  char text[8];
  StrBuf sb = STRBUF_ON(text);
  strbuf_append(&sb, "ab");
  strbuf_appendf(&sb, "%d", 12);
  EXPECT(strcmp(text, "ab12") == 0 && !sb.truncated);
  strbuf_appendf(&sb, "%s", "xyz123");
  EXPECT(strcmp(text, "ab12xyz") == 0 && sb.truncated && sb.len == 7);
  strbuf_append(&sb, "more");
  EXPECT(strcmp(text, "ab12xyz") == 0);

  char small[4];
  StrBuf sb2 = STRBUF_ON(small);
  strbuf_append(&sb2, "a\xC3\xA4z");  // 4 bytes into room for 3: keep "a\xC3\xA4"
  EXPECT(strcmp(small, "a\xC3\xA4") == 0 && sb2.truncated);
  char tiny[3];
  StrBuf sb3 = STRBUF_ON(tiny);
  strbuf_append(&sb3, "a\xC3\xA4");  // room for 2: must drop the half ä
  EXPECT(strcmp(tiny, "a") == 0 && sb3.truncated);
}

static void test_auto_take(void) {
  char *kept;
  {
    AUTO_FREE char *buf = malloc(8);
    EXPECT(buf != NULL);
    kept = TAKE(buf);
    EXPECT(buf == NULL);
  }
  free(kept);  // ASan reports a double free if TAKE did not work
  int arr[5];
  EXPECT(ARRAY_LEN(arr) == 5);
  EXPECT(clamp_u16(-1) == 0 && clamp_u16(70000) == UINT16_MAX && clamp_u16(42) == 42);
}

int main(void) {
  test_vec();
  test_str_dup();
  test_strbuf();
  test_auto_take();
  mem_debug_report();
  if (s_failures == 0) {
    printf("all tests passed\n");
  }
  return s_failures == 0 ? 0 : 1;
}
```

Run, from `watch/`:

```bash
FLAGS="-std=gnu17 -g -O1 -DHOST_TEST -Wall -Wextra -Werror -Wconversion -Wno-unused-parameter \
  -Isrc/c -include src/c/util/mem_debug.h -fno-omit-frame-pointer"
UTIL="src/c/util/vec.c src/c/util/str.c src/c/util/mem_debug.c"

# 1. ASan + UBSan: overflows, use after free, leaks (LeakSanitizer), undefined behavior
gcc $FLAGS -fsanitize=address,undefined -fno-sanitize-recover=all $UTIL test/host/test_util.c -o /tmp/test_asan && /tmp/test_asan

# 2. MEM_DEBUG (no ASan): checks the tracker itself and prints its report
gcc $FLAGS -DMEM_DEBUG $UTIL test/host/test_util.c -o /tmp/test_memdebug && /tmp/test_memdebug
```

(In zsh, write `$=FLAGS` and `$=UTIL`, or use bash.) Both print `all tests passed`. The second also prints `MEM_DEBUG: 0 leaks, 0 B still allocated, peak 4230 B, 116 allocations`. Host `size_t` is 64-bit, the watch's is 32-bit: the tests cover logic, not ARM-specific sizes.

---

## 4. Custom vector

### 4.1 Ideas considered

| Design | For | Against |
|---|---|---|
| `void *` + item size, one implementation | smallest code | no type checking; `memcpy` everywhere; the analyzer sees nothing |
| Everything in macros (stb_ds, kvec style) | no extra functions | unreadable errors; easy to evaluate arguments twice; aliasing hacks |
| **Typed `static inline` wrappers + one shared grow function** | type-safe, readable, only the risky `realloc` logic in one tested place | one macro to define each vector type |
| Fixed-capacity array + count | no heap at all | needs a hard upper limit for lists from the phone |

### 4.2 Recommended implementation

`util/vec.h`:

```c
#pragma once
// Typed, bounds-checked dynamic array.
//
//   static void list_dispose(ShoppingList *list) { DESTROY(free, list->name); }
//   VEC_DEFINE(ListVec, ShoppingList, list_dispose)
//   ListVec lists = {0};
//
// The item destructor runs on remove, clear and free. A zeroed item must be safe to destroy.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Grows `data` to at least `min_cap` items. Returns the new block, or NULL on overflow or
// out of memory; then `data` and `*cap` are unchanged.
void *vec_grow_(void *data, size_t *cap, size_t item_size, size_t min_cap);

#define VEC_NO_DTOR(item) ((void)(item))

#define VEC_DEFINE(Name, T, item_dtor)                                                    \
  typedef struct {                                                                        \
    T *data;                                                                              \
    size_t len;                                                                           \
    size_t cap;                                                                           \
  } Name;                                                                                 \
                                                                                          \
  static inline size_t Name##_len(const Name *v) { return v->len; }                       \
                                                                                          \
  static inline T *Name##_get(Name *v, size_t i) { return i < v->len ? &v->data[i] : NULL; } \
                                                                                          \
  static inline const T *Name##_cget(const Name *v, size_t i) {                           \
    return i < v->len ? &v->data[i] : NULL;                                               \
  }                                                                                       \
                                                                                          \
  static inline bool Name##_reserve(Name *v, size_t cap) {                                \
    if (cap <= v->cap) {                                                                  \
      return true;                                                                        \
    }                                                                                     \
    T *data = vec_grow_(v->data, &v->cap, sizeof(T), cap);                                \
    if (data == NULL) {                                                                   \
      return false;                                                                       \
    }                                                                                     \
    v->data = data;                                                                       \
    return true;                                                                          \
  }                                                                                       \
                                                                                          \
  /* Appends a zeroed item and returns it for filling in. NULL when out of memory. */     \
  static inline T *Name##_push(Name *v) {                                                 \
    if (v->len == SIZE_MAX || !Name##_reserve(v, v->len + 1)) {                           \
      return NULL;                                                                        \
    }                                                                                     \
    T *item = &v->data[v->len++];                                                         \
    memset(item, 0, sizeof *item);                                                        \
    return item;                                                                          \
  }                                                                                       \
                                                                                          \
  /* Destroys item i and moves the following items down. Keeps the order. */              \
  static inline bool Name##_remove(Name *v, size_t i) {                                   \
    if (i >= v->len) {                                                                    \
      return false;                                                                       \
    }                                                                                     \
    item_dtor(&v->data[i]);                                                               \
    memmove(&v->data[i], &v->data[i + 1], (v->len - i - 1) * sizeof(T));                  \
    v->len--;                                                                             \
    return true;                                                                          \
  }                                                                                       \
                                                                                          \
  static inline void Name##_clear(Name *v) {                                              \
    for (size_t i = 0; i < v->len; i++) {                                                 \
      item_dtor(&v->data[i]);                                                             \
    }                                                                                     \
    v->len = 0;                                                                           \
  }                                                                                       \
                                                                                          \
  static inline void Name##_free(Name *v) {                                               \
    Name##_clear(v);                                                                      \
    free(v->data);                                                                        \
    *v = (Name){0};                                                                       \
  }
```

`util/vec.c`:

```c
#include "vec.h"

#include "check.h"

void *vec_grow_(void *data, size_t *cap, size_t item_size, size_t min_cap) {
  // Grow by 1.5x, at least 4 items: less waste than doubling on a 128 KB heap.
  size_t new_cap = *cap < 4 ? 4 : *cap + *cap / 2;
  if (new_cap < min_cap || new_cap < *cap) {
    new_cap = min_cap;
  }
  size_t bytes;
  if (__builtin_mul_overflow(new_cap, item_size, &bytes)) {
    return NULL;
  }
  void *grown = realloc(data, bytes);
  if (grown == NULL) {
    LOG_E("vec: out of memory growing to %u B", (unsigned)bytes);
    return NULL;
  }
  *cap = new_cap;
  return grown;
}
```

### 4.3 Why it looks like this

- **`static inline` functions generated per type**: full type checking, `-Wconversion` applies, readable errors. `static inline` instead of `static` avoids unused-function warnings for the operations you do not use (bug 2 of the report's first kit), and unused ones cost nothing.
- **One out-of-line `vec_grow_`**: the only place with overflow-prone arithmetic and `realloc`, written and tested once. It **returns** the new block instead of writing through a `void **`, which would break strict aliasing for `T *` data (rxi/vec has exactly that bug). `data` and `cap` change only on success, so out-of-memory leaves the vector intact.
- **Out-of-memory is a return value** (`push` returns NULL, `reserve` returns false), never a crash. The firmware's `malloc` returns NULL on OOM, and the app should show an error instead of dying.
- **Growth 1.5x, at least 4 items**: doubling wastes up to half of a block on a 128 KB heap, and during `realloc` old and new block exist at the same time.
- **`__builtin_mul_overflow`** for `count * sizeof(T)`: a huge count from the phone cannot wrap into a small allocation.
- **`push` returns a zeroed slot** instead of taking a `T` by value. You fill the item in place (no 80-byte copies on the small stack), and a zeroed item is always a valid "empty" item.
- **The item destructor is part of the type** (`VEC_DEFINE(ListVec, ShoppingList, list_dispose)`). `remove`, `clear` and `free` cannot forget to free the name of a list. Use `VEC_NO_DTOR` for plain data. Rule: **a zeroed item must be safe to pass to the destructor** (`DESTROY` ignores NULL).
- **`get` / `cget` return NULL when out of range.** `cget` takes a `const` vector and returns a `const` item, which closes the const-correctness hole the report found in its first kit. `remove` returns false for a bad index.
- **No `_init` function**: `ListVec lists = {0};` is the empty vector, and `static ListVec s_lists;` is too.
- **Not included on purpose**: `insert`, `sort` (`qsort` costs 1.5 KB; insertion sort on a few dozen items is enough if you ever need it), iteration macros (`for (size_t i = 0; i < v.len; i++)` over `v.data` is fine *inside* a loop bounded by `len`).

Pointers into the vector (`ListVec_get` results) become invalid after `push`, `remove`, `clear` and `free`. Do not store them; store the index or the id.

---

## 5. Custom strings

### 5.1 What the app needs

1. **Data strings**: list and item names from the phone, at most `maxStringSize: 64` bytes (from `protocol.yaml`). Stored per list, can be many.
2. **Display strings**: header text such as `"5 lists"`, row subtitles. Built from data, shown by `TextLayer`/`MenuLayer`.

No growable string type is needed: everything has a known maximum.

### 5.2 Ideas considered

| Design | For | Against |
|---|---|---|
| `char name[64]` inline in each struct | trivial | 64 B per list even for "Milk"; at 100 lists ~15.7 KB vs ~8.4 KB peak (report) |
| **Owned `char *`, exact size, max length enforced at copy** | small, works directly with all SDK functions | one owner per string, must be freed (the vector destructor does it) |
| Length-prefixed struct with flexible array member | length without `strlen` | every SDK call needs `.data`; nothing to gain at 64 B |
| sds/kstring-style growable string | appending is easy | not needed; both libraries have problems (§2) |
| **`StrBuf` over a caller-owned array** | bounded formatting, truncation is visible | one more small type |

### 5.3 Recommended implementation

`util/str.h`:

```c
#pragma once
// Owned strings and a bounded string builder. No hidden allocation in the builder.
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include "check.h"

// Heap copy of at most max_len bytes of src (stops earlier at NUL), always terminated.
// Cuts at a UTF-8 character boundary. NULL if src is NULL or out of memory. Free with free().
char *str_dup_n(const char *src, size_t max_len);

// Replaces *dst with a copy of src. On failure *dst is unchanged and false is returned.
bool str_set(char **dst, const char *src, size_t max_len);

// Writes into a caller-owned buffer, never past its end, always NUL terminated.
typedef struct {
  char *buf;
  size_t cap;
  size_t len;
  bool truncated;
} StrBuf;

static inline StrBuf strbuf_on_(char *buf, size_t cap) {
  buf[0] = '\0';
  return (StrBuf){.buf = buf, .cap = cap};
}
// Only for arrays: `char text[32]; StrBuf sb = STRBUF_ON(text);`. A pointer does not compile.
#define STRBUF_ON(array) strbuf_on_((array), ARRAY_LEN(array))

void strbuf_append(StrBuf *sb, const char *s);
void strbuf_commit_(StrBuf *sb, int written);

// snprintf into the remaining space. A macro, so GCC still checks the format string.
// `sb` is evaluated several times: pass a plain variable.
#define strbuf_appendf(sb, ...) \
  strbuf_commit_((sb), snprintf((sb)->buf + (sb)->len, (sb)->cap - (sb)->len, __VA_ARGS__))
```

`util/str.c`:

```c
#include "str.h"

#include <string.h>

// Returns len without a trailing UTF-8 character that was cut off, so that truncated
// text never ends in half a character.
static size_t prv_utf8_trim(const char *s, size_t len) {
  size_t start = len;
  while (start > 0 && ((unsigned char)s[start - 1] & 0xC0) == 0x80) {
    start--;
  }
  if (start == 0) {
    return len;
  }
  unsigned char lead = (unsigned char)s[start - 1];
  size_t need = (lead & 0xE0) == 0xC0 ? 2 : (lead & 0xF0) == 0xE0 ? 3 : (lead & 0xF8) == 0xF0 ? 4 : 1;
  return (start - 1) + need > len ? start - 1 : len;
}

char *str_dup_n(const char *src, size_t max_len) {
  if (src == NULL) {
    return NULL;
  }
  size_t len = strnlen(src, max_len);
  if (len == max_len) {
    len = prv_utf8_trim(src, len);
  }
  char *copy = malloc(len + 1);
  if (copy == NULL) {
    return NULL;
  }
  memcpy(copy, src, len);
  copy[len] = '\0';
  return copy;
}

bool str_set(char **dst, const char *src, size_t max_len) {
  char *copy = str_dup_n(src, max_len);
  if (copy == NULL) {
    return false;
  }
  free(*dst);
  *dst = copy;
  return true;
}

static void prv_truncate(StrBuf *sb) {
  sb->len = prv_utf8_trim(sb->buf, sb->cap - 1);
  sb->buf[sb->len] = '\0';
  sb->truncated = true;
}

void strbuf_append(StrBuf *sb, const char *s) {
  size_t room = sb->cap - sb->len;
  size_t n = strnlen(s, room);
  if (n == room) {
    memcpy(sb->buf + sb->len, s, room - 1);
    prv_truncate(sb);
    return;
  }
  memcpy(sb->buf + sb->len, s, n + 1);
  sb->len += n;
}

void strbuf_commit_(StrBuf *sb, int written) {
  if (written < 0) {
    sb->buf[sb->len] = '\0';
    sb->truncated = true;
    return;
  }
  if ((size_t)written >= sb->cap - sb->len) {
    prv_truncate(sb);
    return;
  }
  sb->len += (size_t)written;
}
```

Usage, from the tested list store:

```c
#define NAME_MAX_LEN 64  // protocol.yaml: maxStringSize

typedef struct {
  uint32_t id;
  uint16_t num_items;
  char *name;  // owned
} ShoppingList;

static void prv_list_dispose(ShoppingList *list) { DESTROY(free, list->name); }
VEC_DEFINE(ListVec, ShoppingList, prv_list_dispose)
static ListVec s_lists;

// Reads at most name_max bytes of name, keeps at most NAME_MAX_LEN.
bool list_store_add(uint32_t id, const char *name, size_t name_max, int32_t num_items) {
  AUTO_FREE char *copy = str_dup_n(name, name_max < NAME_MAX_LEN ? name_max : NAME_MAX_LEN);
  if (copy == NULL) {
    return false;
  }
  ShoppingList *list = ListVec_push(&s_lists);
  if (list == NULL) {
    return false;  // copy is freed automatically
  }
  list->id = id;
  list->num_items = clamp_u16(num_items);
  list->name = TAKE(copy);
  return true;
}

// AppMessage: never trust the tuple. Check the type, bound reads by its length.
void list_store_on_tuple(const Tuple *name_tuple, const Tuple *count_tuple) {
  if (name_tuple == NULL || name_tuple->type != TUPLE_CSTRING || count_tuple == NULL) {
    return;
  }
  list_store_add(0, name_tuple->value->cstring, name_tuple->length, count_tuple->value->int32);
}

// Display text into a caller-owned buffer.
void list_store_label(size_t index, char *out, size_t out_size) {
  const ShoppingList *list = list_store_get(index);  // ListVec_cget: NULL when out of range
  if (list == NULL || out_size == 0) {
    return;
  }
  StrBuf sb = {.buf = out, .cap = out_size};
  out[0] = '\0';
  strbuf_append(&sb, list->name);
  strbuf_appendf(&sb, " (%u)", (unsigned)list->num_items);
}
```

(`list_store_on_tuple` also needs to check `count_tuple->type` and `count_tuple->length` before reading `int32`. Left out above for brevity; do not leave it out in the app.)

### 5.4 Why it looks like this

- **`str_dup_n` instead of `strdup`**: the SDK has no `strdup`, and an unbounded copy of phone data is a bug anyway. `strnlen` never reads past `max_len`, so a tuple without a terminating NUL is safe as long as you pass `tuple->length` as the bound (host test: 4 bytes without NUL).
- **UTF-8-safe truncation**: list names come from a phone and may contain umlauts. Cutting at byte 64 can split a 2–4 byte character; the result would render as garbage. `prv_utf8_trim` drops a trailing partial character (host-tested with `ä`).
- **`str_set` allocates first, then frees the old string.** On out-of-memory the old value stays valid.
- **Owned strings are `char *`, not `const char *`**: `free()` takes `void *`, and casting `const` away fails `-Wcast-qual`.
- **`StrBuf` never allocates.** It writes into an array you own: `static` for text that a `TextLayer` shows, or a struct member. `truncated` tells you if something did not fit, instead of silently cutting.
- **`strbuf_appendf` is a macro around `snprintf`**, not a function with `...`: the SDK has no `vsnprintf`, so a varargs function could not forward its arguments. As a macro, GCC still checks the format string against the arguments.
- **`STRBUF_ON(array)` rejects pointers** at compile time (via `ARRAY_LEN`), so the buffer size can never be `sizeof(char *)`. When you only have a pointer and a size (as in `list_store_label`), initialize the struct directly.
- For one-shot formatting, plain `snprintf(buf, sizeof buf, ...)` into an array is fine. `StrBuf` is for building text in several steps.

**Lifetime rule:** `text_layer_set_text` and `menu_cell_basic_draw` do **not** copy the string. A `TextLayer` keeps the pointer until you set another text or destroy the layer. So its buffer must be `static` or a member of a struct that lives at least as long as the layer, **never a local variable**. `menu_cell_basic_draw` draws immediately, so a local buffer is fine there.

---

## 6. Rules that make it safe

Updated version of the report's §6, with the kit from this guide.

1. **One owner per object.** Every heap pointer and SDK object has exactly one owner: a `static s_` variable, a struct member, or a local variable. Free with `DESTROY(fn, ptr)`. Hand over ownership with `TAKE(ptr)`.
2. **Teardown mirrors setup.** Objects created in a window's `load` are destroyed in its `unload`, in exact reverse order. `init` / `deinit` in `main.c` the same. Nothing checks that the lists match: review them side by side, and check the firmware's `Still allocated <0B>`.
3. **Never index arrays from callbacks.** Menu rows, AppMessage indexes and persisted indexes go through `get`/`cget`, which return NULL when out of range. Handle NULL by drawing nothing or ignoring the message.
4. **Strings:**
   - Data from outside: `str_dup_n(src, bound)` with `bound` = min(protocol limit, tuple length).
   - Formatting: `snprintf(buf, sizeof buf, ...)` on arrays only, or `StrBuf`.
   - Never `strcpy`, `strcat`, `sprintf`, `strncpy` (does not terminate), `strtok`.
   - Text shown by a `TextLayer` lives in a `static` or struct buffer, never on the stack.
5. **AppMessage:**
   - Check every tuple: not NULL, expected `type`, `length` big enough for what you read.
   - Copy data inside the callback; tuple memory is gone afterwards.
   - Clamp every number before narrowing (`clamp_u16`).
   - Handlers live in the model. Windows register a change listener in `load` and clear it in `unload`, so a late message cannot reach a destroyed window.
6. **Warnings are decisions, not noise.**
   - Never silence `-Wconversion` with a bare cast: check the range first (clamp or reject), then cast.
   - `#pragma GCC diagnostic` only around third-party includes and in `mem_debug.c`.
   - Never add `-Wno-...` to the wscript to get code through.
7. **libc on Pebble:** no `<assert.h>` (use `ASSERT`), `exit`, `strdup` (use `str_dup_n`), `vsnprintf`. Avoid `qsort` (+1.5 KB), `strtol`, `<ctype.h>`, `%f`, and anything `double`: it pulls in ~1.5 KB of software floating point (`-Wdouble-promotion` catches the implicit cases).
8. **Includes:** `#include "util/base.h"` first in every `.c` file, never `<pebble.h>` directly. Pure modules that run in host tests include `util/check.h` instead.
9. **Guardrails, ideally in CI:**
   - `pebble build -- --analyze` passes.
   - `pebble build -- --sanitize`, install on the emulator, exercise every window, exit the app: the log must contain `Still allocated <0B>` and `MEM_DEBUG: 0 leaks`.
   - Host tests pass under ASan and with `MEM_DEBUG` (§3.7).
10. **Write the rules into `AGENTS.md`.** It still describes the C++ setup (`pebble.hpp`, `runtime.cpp`, C++ conventions) and has to be rewritten for C anyway.

---

## 7. What catches what (measured)

Injected into the test project; "compile" means every build mode.

| Bug | Caught by | How |
|---|---|---|
| Implicit narrowing (`int32_t` → `uint16_t`) | compile | `-Wconversion` |
| Sign change (`int` → `size_t`) | compile | `-Wsign-conversion` (part of `-Wconversion` in C) |
| `float` promoted to `double` | compile | `-Wdouble-promotion` |
| Too-small `snprintf` buffer (`"n=%d"` into `char[4]`) | compile | `-Wformat-truncation=2` |
| Wrong `snprintf` / `APP_LOG` argument type | compile | `-Wformat`; `APP_LOG` only with `sdk_attrs.h` |
| Variable-length array / unbounded stack | compile | `-Wvla`, `-Wstack-usage` |
| Use after `free` / after SDK destroy | compile | `-Wuse-after-free=3` (SDK only with `sdk_attrs.h`) |
| Callback cast to wrong function type | compile | `-Werror=cast-function-type` |
| `const` cast away | compile | `-Wcast-qual` |
| Unused static function | compile | `-Werror=unused-function` |
| Same global defined in two files | link | `-fno-common` |
| `free()` on an SDK object | compile | `-Wmismatched-dealloc` + `sdk_attrs.h` |
| Leak on an early-return path (`malloc`) | `--analyze` | `-Wanalyzer-malloc-leak` |
| Leak of an SDK object in a local variable | `--analyze` | needs `sdk_attrs.h` |
| Double free / double destroy | compile + `--analyze` | |
| Unchecked `malloc` result | `--analyze` | `-Wanalyzer-possible-null-dereference` |
| `goto` over a cleanup variable | compile (not with `--debug`), `--analyze` | `-Wmaybe-uninitialized`, analyzer |
| Out-of-bounds array write (known size) | `--sanitize` (runtime trap) | UBSan `bounds-strict`; verified in the disassembly, not run |
| Heap write past a block | `MEM_DEBUG` (runtime, at `free`) / host ASan | |
| Leak anywhere (app `malloc`) | `MEM_DEBUG` report with file:line | |
| Local vector never freed | **not statically**; `MEM_DEBUG` at runtime | analyzer loses track at `realloc` in `vec.c` |
| Forgotten destroy of a `static`/member SDK object | **only the firmware's `Still allocated`** | |
| `TextLayer` text in a stack buffer | **nothing**: review | |
| Use after free across callbacks (`static` pointers) | partly: `DESTROY` sets NULL → NULL crash | |

---

## 8. For AI agents: validating the finished port

This section is for an AI agent reviewing the port after the owner implemented it. Goal: find bugs and deviations from this guide, report them; do not silently rewrite the owner's code. The owner implements; you validate.

### 8.1 Facts about this environment

- **The SDK compiler is GCC 14.2** (`arm-none-eabi-gcc`, inside the SDK at `~/.local/share/pebble-sdk/SDKs/4.44/toolchain/arm-none-eabi/bin/`). It is not on `PATH`. `objdump`, `nm` and `addr2line` are in the same directory.
- **`pebble build` prints a traceback about `settings.json`** in sandboxes; ignore it (see `AGENTS.md`). In zsh, scripts must use `$=VAR` for word splitting.
- **The emulator may not start in a sandbox**: `qemu-pebble: Could not open '.../pebble-sdk/4.44/emery/qemu_spi_flash.bin': Read-only file system`. Then you cannot do the runtime checks. Tell the user and ask them to run them, do not skip them silently.
- **`-Werror=<flag>` resets a leveled warning to level 1**, wherever it appears on the command line. The wscript uses `-Werror=format-truncation=2` for that reason. Check this if anyone edits `C_ERRORS`.
- **`-Wundef` cannot be used**: the SDK's `xsffi.h` fails it.
- **`pebble.h` cannot be compiled by host GCC** (glibc `time.h` conflict). Host tests use `-DHOST_TEST` and must not include `pebble.h`.
- **Force-including `pebble.h` (`-include`) breaks the SDK's generated `resource_ids.auto.c`.** Only `mem_debug.h` may be force-included.
- **`RELEASE` is defined in every build**, also with `pebble build --debug`. Debug builds are recognizable by `PBL_DEBUG`.
- **`pebble.h` typedefs `tm`**: a local variable named `tm` fails `-Wshadow`. Not a bug in the code, just rename the variable.
- **Analyzer builds do not zero locals** (`-ftrivial-auto-var-init` is off there). Never install an `--analyze` build.

### 8.2 Validation procedure

Run everything from `watch/`. Every step must pass; report each failure with file:line.

1. **Clean build, all modes**, each must finish without warnings:
   ```bash
   pebble clean
   pebble build
   pebble build -- --analyze
   pebble build -- --sanitize
   pebble build --debug -- --sanitize
   ```
   Then `pebble build -- --stack-protector` if `util/stack_guard.c` exists.
2. **Host tests**: both commands from §3.7. Add tests for any new pure module (e.g. the AppMessage decoder) before signing off.
3. **Emulator smoke test** with the sanitizer build:
   ```bash
   pebble build -- --sanitize
   pebble install --emulator emery --logs   # in the background, or a second terminal
   # drive every window: pebble emu-button click select / down / back ...
   # send test data:     pebble send-app-message ... (also out-of-range values: -1, 70000, 200-char names)
   pebble emu-button click back --repeat 5    # leave the app
   ```
   Required in the log: `MEM_DEBUG: 0 leaks` and `Still allocated <0B>`; no `PANIC`, no `LEAK`, no crash. Take screenshots (`AGENTS.md`) of every window.
4. **Grep checks.** Each hit needs a justification or is a finding:
   ```bash
   cd src/c
   # forbidden or risky libc calls
   grep -rnE '\b(strcpy|strcat|sprintf|vsprintf|strncpy|strtok|gets|atoi|atol|strtol|qsort|strdup)\s*\(' .
   grep -rn '<assert.h>\|<ctype.h>\|<time.h>' .
   # floating point
   grep -rnE '\b(double|float)\b|%[0-9.]*[fFeEgG]' .
   # include discipline: pebble.h only in util/base.h and util/sdk_attrs.h
   grep -rn '#include <pebble.h>' .
   grep -rLE '#include "util/(base|check)\.h"' --include='*.c' .   # files missing the base include
   # warning suppression: only around third-party includes and in mem_debug.c
   grep -rn 'pragma GCC diagnostic' .
   # casts that may hide a narrowing: each must follow a range check or clamp
   grep -rnE '\((u?int(8|16|32|64)_t|char|short|int|unsigned|size_t|long)\)' .
   # destroy calls not going through DESTROY (allowed only right before the pointer goes out of scope)
   grep -rnE '\b[a-z_]+_destroy\(|\bfree\(' . | grep -v 'DESTROY(' | grep -v 'util/'
   # text_layer_set_text: check the lifetime of every argument (rule 4)
   grep -rn 'text_layer_set_text' .
   # direct data access into vectors outside loops bounded by .len
   grep -rnE '\.data\[|->data\[' . | grep -v 'util/vec.h'
   ```
5. **Compare the kit with this guide.** Diff `util/*.{h,c}` against the code blocks in §3–§5. Deviations are allowed, but check each one against the "why" sections. Typical regressions: `static` instead of `static inline` in `vec.h`; a `void **` cast in `vec_grow_` or `auto_free_`; `push` assigning `realloc` directly to `v->data`; `DESTROY` without the NULL check; plain `__malloc__` in `sdk_attrs.h`; `-include` of a header that includes `pebble.h`.
6. **Manual review**: the checks in §8.3, which no tool covers.

### 8.3 Manual review checklist

These are the gaps in §7: no tool finds them.

- [ ] **Teardown matches setup.** For every window: list the creates in `load` and the `DESTROY`s in `unload`; they must match one to one, in reverse order. Same for `init`/`deinit` and for `app_message_register_*` / `*_service_subscribe` vs. their deregistration.
- [ ] **Every `static` pointer to an SDK object or heap block is set to NULL when destroyed** (i.e. destroyed with `DESTROY`), so later callbacks see NULL.
- [ ] **Callbacks that can run after teardown** (AppMessage handlers, timers, animations, service handlers) either get unregistered in `unload`/`deinit` or check their target for NULL.
- [ ] **`TextLayer` texts** point to `static` or struct storage that outlives the layer. No stack buffers, no `str_set` on a string while a layer still shows the old pointer (`str_set` frees it).
- [ ] **AppMessage handlers** check each tuple's `type` and `length` before reading `value`, and bound string reads by `length`.
- [ ] **Every narrowing cast** of a value from the phone, persist storage or arithmetic is preceded by a range check or uses `clamp_*`.
- [ ] **Out-of-memory paths**: every `malloc`, `str_dup_n`, `*_push`, `*_reserve` and SDK `*_create` result is checked, and the failure path does not leak what was already created (`AUTO_FREE`/`AUTO_DESTROY` + `TAKE`, or explicit cleanup).
- [ ] **Cleanup variables** (`AUTO_FREE`, `AUTO_DESTROY`) are initialized at the declaration, declared before any `goto`/early return, and leave scope only through `TAKE` when they must survive.
- [ ] **No pointer into a vector is stored** across `push`/`remove`/`clear`/`free`.
- [ ] **Vector item destructors** free everything the item owns, and handle a zeroed item.
- [ ] **`ASSERT` only for impossible states**, not for out-of-memory or bad phone data.
- [ ] **New SDK create functions** used in the code are added to `sdk_attrs.h` (except self-freeing ones).
- [ ] **`mem_debug_report()`** is the last call in `main()`.
- [ ] **`AGENTS.md`** describes the C setup and contains the rules from §6 (ask the owner before editing it).

### 8.4 Still unverified at the time of writing

Verify these once on the emulator (or ask the user to) and update this guide with the result:

1. **`snprintf` return value on Pebble.** `StrBuf` assumes the C standard: on truncation, `snprintf` returns the length the full output *would* have had. If Pebble's `snprintf` returns the number of bytes actually written instead, `truncated` stays false on truncation (no overflow, only a missed flag). Test: `char b[4]; int n = snprintf(b, sizeof b, "hello");` must log `n == 5`.
2. **UBSan trap at runtime.** The trap instruction is present in the disassembly. Check that it crashes the app cleanly and that `addr2line` on the logged PC points at the faulting line.
3. **`MEM_DEBUG` on the watch**: alignment of the user pointer (the firmware `malloc` alignment is not documented), log output format, report at exit.
4. **Stack protector with `-fPIE`**: an intentional local buffer overflow must log `PANIC: stack overflow detected` and crash.
5. **`-Wstack-usage=1024`** is a per-function budget, not derived from the real app stack size. If the app stack turns out to be small, lower it.
