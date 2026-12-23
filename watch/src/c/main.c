#include <pebble.h>

#include "ui/lists_overview.h"

static Window *_lists_overview;

static void _init() {
  _lists_overview = create_lists_overview();
  window_stack_push(_lists_overview, true);
}

static void _deinit() {
  window_destroy(_lists_overview);
}

int main(void) {
  _init();
  app_event_loop();
  _deinit();
}
