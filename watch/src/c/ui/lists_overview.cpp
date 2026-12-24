#include "lists_overview.hpp"

ListsOverview::ListsOverview() {
  setBackgroundColor(GColorBlack);
}

void ListsOverview::onLoad() {
  Layer *window_layer = this->getRootLayer();
  GRect bounds = layer_get_bounds(window_layer);

  this->menuLayer.emplace(*this, bounds);

  // Add it as a child layer to the Window's root layer
  layer_add_child(window_layer, this->menuLayer->getLayer());

  // Sample data
  this->menuLayer->addShoppingList(
      {.id = {.byte15 = 1}, .name = "Groceries", .numItems = 12});
  this->menuLayer->addShoppingList(
      {.id = {.byte15 = 2}, .name = "Drugstore", .numItems = 4});
  this->menuLayer->addShoppingList(
      {.id = {.byte15 = 3}, .name = "Hardware Store", .numItems = 7});
  this->menuLayer->addShoppingList(
      {.id = {.byte15 = 4}, .name = "Bakery", .numItems = 2});
  this->menuLayer->addShoppingList(
      {.id = {.byte15 = 5}, .name = "Birthday Party", .numItems = 15});

  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::onUnload() {
  this->menuLayer.reset();
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}
