#include "lists_menu.h"

#include "ui/colors.h"

struct ListsMenu {
  MenuLayer *layer;
};

uint16_t get_num_rows(MenuLayer *_, uint16_t sectionIndex,
                      void *callback_context) {
  MenuLayer *this = (MenuLayer *)callback_context;
  (void)this;
  return 0;
}

int16_t get_header_height(MenuLayer *_, uint16_t sectionIndex,
                          void *callback_context) {
  MenuLayer *this = (MenuLayer *)callback_context;
  (void)this;
  return 0;
}

void draw_row(GContext *ctx, const Layer *cell_layer, MenuIndex *cell_index,
              void *callback_context) {
  MenuLayer *this = (MenuLayer *)callback_context;
  (void)this;
}

void draw_header(GContext *ctx, const Layer *cell_layer, uint16_t section_index,
                 void *callback_context) {
  MenuLayer *this = (MenuLayer *)callback_context;
  (void)this;
}

void select_click(MenuLayer *_, MenuIndex *cell_index, void *callback_context) {
  MenuLayer *this = (MenuLayer *)callback_context;
  (void)this;
}

ListsMenu *lists_menu_create(Window *window, GRect frame) {
  AUTO_VAR(MenuLayer) layer = menu_layer_create(frame);
  AUTO_FREE ListsMenu *menu = calloc(1, sizeof(ListsMenu));
  if (!layer || !menu) {
    return NULL;
  }

  menu_layer_set_normal_colors(layer, APP_COLOR_BACKGROUND,
                               APP_COLOR_ON_BACKGROUND);
  menu_layer_set_highlight_colors(layer, APP_COLOR_HIGHLIGHT,
                                  APP_COLOR_ON_HIGHLIGHT);

  menu_layer_set_callbacks(layer, menu,
                           (MenuLayerCallbacks){
                               .get_num_rows = get_num_rows,
                               .get_header_height = get_header_height,
                               .draw_row = draw_row,
                               .draw_header = draw_header,
                               .select_click = select_click,
                           });

  // last
  menu_layer_set_click_config_onto_window(layer, window);

  menu->layer = TAKE(layer);
  return TAKE(menu);
}

void lists_menu_destroy(ListsMenu *layer) {
  if (!layer) {
    return;
  }

  // TODO ???
  window_set_click_config_provider(NULL, NULL);

  DESTROY(menu_layer_destroy, layer->layer);
  DESTROY(free, layer);
}

//
