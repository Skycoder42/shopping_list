#pragma once

// cspell:ignore IWYU

// C++ entry point to the Pebble SDK. Always include this instead of <pebble.h>:
// the SDK header has no `extern "C"` guard of its own.

// The standard headers used by pebble.h must be included first, because they
// may not be included from within an `extern "C"` block.

// IWYU pragma: begin_exports
#include <locale.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// pebble.h replaces functions such as write() with macros that break <memory>,
// so it must be included first as well.
#include <memory>

extern "C" {
#include <pebble.h>
}
// IWYU pragma: end_exports
