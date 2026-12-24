#include "lists_overview.h"

#include "../core/linked_list.h"

struct ShoppingListNode {
  struct LinkedListNode node;
  char *name;
};

struct OverviewData {
  struct ShoppingListNode *shopping_lists;
};

static void _on_load(Window *window) {
  struct OverviewData *data = calloc(1, sizeof(struct OverviewData));
  window_set_user_data(window, data);
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

static void _on_unload(Window *window) {
  struct OverviewData *data = window_get_user_data(window);

  LINKED_LIST_FREE(data->shopping_lists);
  free(data);

  window_set_user_data(window, NULL);
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}

static void _on_appear(Window *window) {
  struct OverviewData *data = window_get_user_data(window);
  struct ShoppingListNode *sample_list =
      calloc(1, sizeof(struct ShoppingListNode));
  data->shopping_lists = sample_list;
}

static void _on_disappear(Window *window) {}

Window *create_lists_overview(void) {
  Window *window = window_create();

  window_set_background_color(window, GColorBlack);
  window_set_window_handlers(window, (WindowHandlers){
                                         .load = _on_load,
                                         .unload = _on_unload,
                                         .appear = _on_appear,
                                         .disappear = _on_disappear,
                                     });

  return window;
}
