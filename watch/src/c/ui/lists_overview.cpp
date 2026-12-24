#include "lists_overview.hpp"

ListsOverview::ListsOverview() {
  set_background_color(GColorBlack);
}

void ListsOverview::on_load() {
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::on_unload() {
  _shopping_lists.clear();
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}

void ListsOverview::on_appear() {
  // Sample data. Replaces the old content, as this runs on every appearance.
  _shopping_lists.assign(1, ShoppingList{});
}
