#include "list_overview.h"

#include "data/shopping_list.h"
#include "layers/list_menu.h"
#include "ui/colors.h"
#include "ui/layers/progress_layer.h"
#include "util/check.h"

DECLARE_INITIALIZERS(ListOverview, list_overview, void)

static void _on_load(Window *window);
static void _on_unload(Window *window);

struct ListOverview {
  Window *window;
  ShoppingListVector *lists;

  // NULL until on_load
  StatusBarLayer *statusBar;
  ProgressLayer *progress;
  ListMenu *menu;
};

#define RESOLVE_THIS                                                           \
  ListOverview *this = (ListOverview *)window_get_user_data(window);           \
  ASSERT(this && this->window && this->lists);

static inline ListOverviewInit *_list_overview_alloc(void) {
  AUTO_FREE ListOverview *overview = calloc(1, sizeof(ListOverview));
  AUTO_VAR(Window) window = window_create();
  AUTO_VAR(ShoppingListVector) lists = shopping_list_vector_create(5);
  if (!overview || !window || !lists) {
    return NULL;
  }

  overview->window = TAKE(window);
  overview->lists = TAKE(lists);
  return TAKE(overview);
}

ListOverview *list_overview_create(void) {
  AUTO_VAR(ListOverviewInit) overview = _list_overview_alloc();
  if (!overview) {
    return NULL;
  }

  window_set_user_data(overview->window, overview);
  window_set_window_handlers(overview->window, (WindowHandlers){
                                                   .load = _on_load,
                                                   .unload = _on_unload,
                                               });

  return TAKE(overview);
}

void list_overview_destroy(ListOverview *window) {
  if (!window) {
    return;
  }

  _list_overview_free(window);
}

static inline void _list_overview_free(ListOverview *overview) {
  DESTROY(list_menu_destroy, overview->menu);
  DESTROY(progress_layer_destroy, overview->progress);
  DESTROY(status_bar_layer_destroy, overview->statusBar);

  DESTROY(shopping_list_vector_destroy, overview->lists);
  DESTROY(window_destroy, overview->window);
  DESTROY(free, overview);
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
}
