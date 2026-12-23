#include "lists_overview.h"

static void _on_load(Window *window) {}

static void _on_unload(Window *window) {}

Window *create_lists_overview(void) {
  Window *window = window_create();

  window_set_background_color(window, GColorBlack);
  window_set_window_handlers(window, (WindowHandlers){
                                         .load = _on_load,
                                         .unload = _on_unload,
                                     });

  return window;
}
