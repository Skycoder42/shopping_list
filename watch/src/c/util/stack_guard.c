// Runtime support for `pebble build -- --stack-protector` (-fstack-protector-strong).
// The SDK provides neither symbol. GCC defines __SSP_STRONG__ (or __SSP__/__SSP_ALL__/
// __SSP_EXPLICIT__ for the other variants) only when the protector is on, so normal
// builds compile this file to nothing.
#if defined(__SSP__) || defined(__SSP_STRONG__) || defined(__SSP_ALL__) ||             \
    defined(__SSP_EXPLICIT__)
#include "check.h"

void __stack_chk_fail(void) __attribute__((noreturn));
extern uintptr_t __stack_chk_guard;

// A fixed value: the app has no source of randomness before main(), and changing the guard
// while functions are running would trigger false alarms.
uintptr_t __stack_chk_guard = 0x595e9fbdu;

void __stack_chk_fail(void) {
  PANIC("stack overflow detected (stack protector)");
}
#endif
