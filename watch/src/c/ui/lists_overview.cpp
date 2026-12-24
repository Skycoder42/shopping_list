#include "lists_overview.hpp"

ListsOverview::ListsOverview() {
  setBackgroundColor(GColorBlack);
}

void ListsOverview::onLoad() {
  Layer *window_layer = getRootLayer();
  GRect bounds = layer_get_bounds(window_layer);

  // Create the time TextLayer
  timeLayer =
      text_layer_create(GRect(0, PBL_IF_ROUND_ELSE(58, 52), bounds.size.w, 50));
  text_layer_set_background_color(timeLayer, GColorClear);
  text_layer_set_text_color(timeLayer, GColorWhite);
  text_layer_set_font(timeLayer,
                      fonts_get_system_font(FONT_KEY_BITHAM_42_BOLD));
  text_layer_set_text_alignment(timeLayer, GTextAlignmentCenter);
  text_layer_set_text(timeLayer, "12:34");

  // Add it as a child layer to the Window's root layer
  layer_add_child(window_layer, text_layer_get_layer(timeLayer));

  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::onUnload() {
  shoppingLists.clear();
  text_layer_destroy(timeLayer);
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}

void ListsOverview::onAppear() {
  // Sample data. Replaces the old content, as this runs on every appearance.
  shoppingLists.assign(1, ShoppingList{});
}
