// Minimal C++ runtime for Pebble apps.
//
// The versions in libstdc++ depend on exceptions and on system calls that do
// not exist on the watch. As exceptions are disabled, all errors crash the app.

#include <new>

#include "pebble.hpp"

void *operator new(size_t size, const std::nothrow_t &) noexcept {
  return malloc(size);
}

void *operator new(size_t size) {
  void *ptr = malloc(size);
  if (ptr == nullptr) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Out of memory: failed to allocate %u bytes",
            static_cast<unsigned>(size));
    __builtin_trap();
  }
  return ptr;
}

void *operator new[](size_t size, const std::nothrow_t &) noexcept {
  return malloc(size);
}

void *operator new[](size_t size) {
  return operator new(size);
}

void operator delete(void *ptr) noexcept {
  free(ptr);
}

void operator delete(void *ptr, size_t) noexcept {
  free(ptr);
}

void operator delete[](void *ptr) noexcept {
  free(ptr);
}

void operator delete[](void *ptr, size_t) noexcept {
  free(ptr);
}

extern "C" void abort() {
  __builtin_trap();
}

extern "C" [[noreturn]] void __cxa_pure_virtual() {
  __builtin_trap();
}

// Called by the standard library containers instead of `throw`.
namespace std {

[[noreturn]] static void _fail(const char *what) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "C++ runtime error: %s", what);
  __builtin_trap();
}

[[noreturn]] void __throw_bad_alloc() {
  _fail("bad_alloc");
}

[[noreturn]] void __throw_bad_array_new_length() {
  _fail("bad_array_new_length");
}

[[noreturn]] void __throw_bad_function_call() {
  _fail("bad_function_call");
}

[[noreturn]] void __throw_length_error(const char *what) {
  _fail(what);
}

[[noreturn]] void __throw_logic_error(const char *what) {
  _fail(what);
}

[[noreturn]] void __throw_out_of_range(const char *what) {
  _fail(what);
}

[[noreturn]] void __throw_out_of_range_fmt(const char *format, ...) {
  _fail(format);
}

} // namespace std
