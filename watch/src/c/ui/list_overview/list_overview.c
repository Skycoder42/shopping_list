#include "list_overview.h"

#include "data/shopping_list.h"
#include "layers/list_menu.h"
#include "ui/colors.h"

static void _on_load(Window *window);
static void _on_unload(Window *window);

struct ListOverview {
  Window *window;
  ShoppingListVector *lists;

  // NULL until on_load
  ListMenu *menu;
};

#define RESOLVE_THIS                                                           \
  ListOverview *this = (ListOverview *)window_get_user_data(window);           \
  ASSERT(this && this->window && this->lists);

ListOverview *list_overview_create(void) {
  AUTO_FREE ListOverview *overview = calloc(1, sizeof(ListOverview));
  AUTO_VAR(Window) window = window_create();
  AUTO_VAR(ShoppingListVector) lists = shopping_list_vector_create(5);
  if (!overview || !window || !lists) {
    return NULL;
  }

  window_set_user_data(window, overview);
  window_set_window_handlers(window, (WindowHandlers){
                                         .load = _on_load,
                                         .unload = _on_unload,
                                     });

  overview->window = TAKE(window);
  overview->lists = TAKE(lists);
  return TAKE(overview);
}

void list_overview_destroy(ListOverview *window) {
  if (!window) {
    return;
  }

  DESTROY(list_menu_destroy, window->menu);
  DESTROY(shopping_list_vector_destroy, window->lists);
  DESTROY(window_destroy, window->window);
  DESTROY(free, window);
}

Window *list_overview_get_window(ListOverview *overview) {
  ASSERT(overview && overview->window);
  return overview->window;
}

static void _on_load(Window *window) {
  RESOLVE_THIS
  ASSERT(!this->menu);

  // TODO DBG REMOVE FILL SAMPLE DATA
  // False positive: the vector owns the names, but the analyzer cannot see into
  // shopping_list_vector_push
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wanalyzer-malloc-leak"
  for (uint8_t i = 0; i < 5; ++i) {
    ShoppingList *item = shopping_list_vector_push(this->lists);
    ASSERT(item);
    item->id = (Uuid){.byte15 = i + 1};
    item->name = str_dup("Groceries");
    ASSERT(item->name);
    item->numItems = 2 * i;
  }
#pragma GCC diagnostic pop

  Layer *rootLayer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(rootLayer);

  window_set_background_color(this->window, APP_COLOR_BACKGROUND);

  AUTO_VAR(ListMenu) menu = list_menu_create(window, bounds, this->lists);
  layer_add_child(rootLayer, list_menu_get_layer(menu));
  this->menu = TAKE(menu);
}

static void _on_unload(Window *window) {
  RESOLVE_THIS

  DESTROY(list_menu_destroy, this->menu);
}
