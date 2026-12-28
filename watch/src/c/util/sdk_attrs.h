#pragma once
// Redeclares SDK functions with attributes the SDK header lacks

#include <pebble.h>

#include "check.h" // IWYU pragma: keep

// Pairs each create function with its destroy function
#define SDK_OWNED_BY(destroy) __attribute__((__malloc__(destroy, 1)))

// Every SDK create/destroy pair and the AUTO_VAR support for its type,
// generated from pebble.h by tool/gen_sdk_owned.py.
#include "sdk_owned.gen.h"

// The SDK declares app_log() without a format attribute, so APP_LOG arguments
// are unchecked.
void app_log(uint8_t log_level, const char *src_filename, int src_line_number,
             const char *fmt, ...) __attribute__((format(printf, 4, 5)));
