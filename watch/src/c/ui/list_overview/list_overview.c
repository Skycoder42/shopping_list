#include "list_overview.h"

#include "data/models/shopping_list.h"
#include "layers/list_menu.h"
#include "ui/colors.h"
#include "ui/layers/progress_layer.h"
#include "util/check.h"
#include <string.h>

static void _on_load(Window *window);
static void _on_unload(Window *window);

typedef struct {
  Window *window;
  ShoppingListVector *lists;

  // NULL until on_load
  StatusBarLayer *statusBar;
  ProgressLayer *progress;
  ListMenu *menu;
} ListOverview;

#define RESOLVE_THIS                                                           \
  ListOverview *this = (ListOverview *)window_get_user_data(window);           \
  ASSERT(this && this->window && this->lists);

bool list_overview_create(bool animated) {
  AUTO_FREE ListOverview *overview = calloc(1, sizeof(ListOverview));
  AUTO_VAR(Window) window = window_create();
  AUTO_VAR(ShoppingListVector) lists = shopping_list_vector_create(5);
  if (!overview || !window || !lists) {
    return false;
  }
  overview->window = TAKE(window);
  overview->lists = TAKE(lists);

  window_set_user_data(overview->window, overview);
  window_set_window_handlers(overview->window, (WindowHandlers){
                                                   .load = _on_load,
                                                   .unload = _on_unload,
                                               });
  window_stack_push(overview->window, animated);

  TAKE(overview);
  return true;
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
    const ShoppingList itemInit = {.id = {.byte15 = i + 1},
                                   .name = str_dup("Groceries"),
                                   .numItems = 2 * i};
    ASSERT(itemInit.name);

    ShoppingList *item = shopping_list_vector_push(this->lists);
    memcpy(item, &itemInit, sizeof(*item));
  }
#pragma GCC diagnostic pop

  Layer *rootLayer = window_get_root_layer(window);
  const GRect windowBounds = layer_get_bounds(rootLayer);

  window_set_background_color(this->window, APP_COLOR_BACKGROUND);

  AUTO_VAR(StatusBarLayer) statusBar = status_bar_layer_create();
  status_bar_layer_set_colors(statusBar, APP_COLOR_BACKGROUND,
                              APP_COLOR_ON_BACKGROUND);
  status_bar_layer_set_separator_mode(statusBar,
                                      StatusBarLayerSeparatorModeDotted);
  layer_add_child(rootLayer, status_bar_layer_get_layer(statusBar));

  const int16_t iconOffset = windowBounds.size.w - STATUS_BAR_LAYER_HEIGHT;
  const GRect iconFrame =
      GRect(iconOffset, 0, STATUS_BAR_LAYER_HEIGHT, STATUS_BAR_LAYER_HEIGHT);
  AUTO_VAR(ProgressLayer) progress = progress_layer_create(iconFrame);
  layer_add_child(status_bar_layer_get_layer(statusBar),
                  progress_layer_get_layer(progress));

  const GRect menuFrame =
      grect_inset(windowBounds, GEdgeInsets4(STATUS_BAR_LAYER_HEIGHT, 0, 0, 0));
  AUTO_VAR(ListMenu) menu = list_menu_create(window, menuFrame, this->lists);
  layer_add_child(rootLayer, list_menu_get_layer(menu));

  this->statusBar = TAKE(statusBar);
  this->progress = TAKE(progress);
  this->menu = TAKE(menu);
}

static void _on_unload(Window *window) {
  RESOLVE_THIS

  DESTROY(list_menu_destroy, this->menu);
  DESTROY(progress_layer_destroy, this->progress);
  DESTROY(status_bar_layer_destroy, this->statusBar);

  DESTROY(shopping_list_vector_destroy, this->lists);
  DESTROY(window_destroy, this->window);
  DESTROY(free, this);
}
