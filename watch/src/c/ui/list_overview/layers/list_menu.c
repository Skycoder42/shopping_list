#include "list_menu.h"

#include "ui/colors.h"
#include "util/check.h"

DECLARE_INITIALIZERS(ListMenu, list_menu, GRect frame,
                     ShoppingListVector *lists)

static uint16_t _get_num_rows(MenuLayer *_, uint16_t sectionIndex,
                              void *callback_context);
static int16_t _get_header_height(MenuLayer *_, uint16_t sectionIndex,
                                  void *callback_context);
static void _draw_row(GContext *ctx, const Layer *cell_layer,
                      MenuIndex *cell_index, void *callback_context);
static void _draw_header(GContext *ctx, const Layer *cell_layer,
                         uint16_t section_index, void *callback_context);
static void _select_click(MenuLayer *_, MenuIndex *cell_index,
                          void *callback_context);

struct ListMenu {
  MenuLayer *layer;
  ShoppingListVector *lists;
};

#define this ((ListMenu *)callback_context)

static inline ListMenuInit *_list_menu_alloc(GRect frame,
                                             ShoppingListVector *lists) {
  AUTO_FREE ListMenu *menu = calloc(1, sizeof(ListMenu));
  AUTO_VAR(MenuLayer) layer = menu_layer_create(frame);
  if (!layer || !menu || !lists) {
    return NULL;
  }
  menu->layer = TAKE(layer);
  menu->lists = lists;
  return TAKE(menu);
}

ListMenu *list_menu_create(Window *window, GRect frame,
                           ShoppingListVector *lists) {
  ASSERT(window && lists);

  AUTO_VAR(ListMenuInit) menu = _list_menu_alloc(frame, lists);
  if (!menu) {
    return NULL;
  }

  menu_layer_set_normal_colors(menu->layer, APP_COLOR_BACKGROUND,
                               APP_COLOR_ON_BACKGROUND);
  menu_layer_set_highlight_colors(menu->layer, APP_COLOR_HIGHLIGHT,
                                  APP_COLOR_ON_HIGHLIGHT);

  menu_layer_set_callbacks(menu->layer, menu,
                           (MenuLayerCallbacks){
                               .get_num_rows = _get_num_rows,
                               .get_header_height = _get_header_height,
                               .draw_row = _draw_row,
                               .draw_header = _draw_header,
                               .select_click = _select_click,
                           });

  menu_layer_set_click_config_onto_window(menu->layer, window);

  return TAKE(menu);
}

void list_menu_destroy(ListMenu *layer) {
  if (!layer) {
    return;
  }

  _list_menu_free(layer);
}

static inline void _list_menu_free(ListMenu *menu) {
  DESTROY(menu_layer_destroy, menu->layer);
  DESTROY(free, menu);
}

Layer *list_menu_get_layer(ListMenu *layer) {
  ASSERT(layer && layer->layer);
  return menu_layer_get_layer(layer->layer);
}

static int16_t _get_header_height(MenuLayer *_, uint16_t sectionIndex,
                                  void *callback_context) {
  return MENU_CELL_BASIC_HEADER_HEIGHT;
}

static void _draw_header(GContext *ctx, const Layer *cell_layer,
                         uint16_t section_index, void *callback_context) {
  menu_cell_basic_header_draw(ctx, cell_layer, "Shopping Lists");
}

static uint16_t _get_num_rows(MenuLayer *_, uint16_t sectionIndex,
                              void *callback_context) {
  ASSERT(this && this->lists);
  return shopping_list_vector_len(this->lists);
}

static void _draw_row(GContext *ctx, const Layer *cell_layer,
                      MenuIndex *cell_index, void *callback_context) {
  ASSERT(this && this->lists);
  const ShoppingList *list =
      shopping_list_vector_cget(this->lists, cell_index->row);
  ASSERT(list);

  char subtitle[sizeof("Items: 65535")];
  snprintf(subtitle, sizeof(subtitle), "Items: %u", list->numItems);

  menu_cell_basic_draw(ctx, cell_layer, list->name, subtitle, NULL);
}

static void _select_click(MenuLayer *_, MenuIndex *cell_index,
                          void *callback_context) {
  ASSERT(this && this->lists);
  const ShoppingList *list =
      shopping_list_vector_cget(this->lists, cell_index->row);
  if (!list) {
    LOG_W("Found no item at index %u", cell_index->row);
    return;
  }

  LOG_I("Selected list: %s", list->name);
}
