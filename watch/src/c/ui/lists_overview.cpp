#include "lists_overview.hpp"
#include "c/ui/colors.hpp"
#include "ui/graphics/p_bitmap.hpp"

ListsOverview::ListsOverview() {
  setBackgroundColor(GColorBlack);
}

void ListsOverview::onLoad() {
  const auto window_layer = this->getRootLayer();
  const auto windowBounds = layer_get_bounds(window_layer);

  // create the default status bar
  this->statusBar.emplace();
  this->statusBar->setColors(Colors::background, Colors::onBackground);
  this->statusBar->setSeparatorMode(StatusBarLayerSeparatorModeDotted);
  layer_add_child(window_layer, this->statusBar->getLayer());

  // add the loading icon to it
  const int16_t iconOffset = windowBounds.size.w - STATUS_BAR_LAYER_HEIGHT;
  const auto iconBounds =
      GRect(iconOffset, 0, STATUS_BAR_LAYER_HEIGHT, STATUS_BAR_LAYER_HEIGHT);

  this->loadingIcon.emplace(iconBounds);
  this->loadingIcon->setCompositingMode(GCompOpSet);
  this->loadingIcon->setAlignment(GAlignCenter);
  this->loadingIcon->setBitmap(
      PBitmap::createWithResource(RESOURCE_ID_ICON_LOADING));
  layer_add_child(this->statusBar->getLayer(), this->loadingIcon->getLayer());

  const auto menuBounds =
      grect_inset(windowBounds, GEdgeInsets4(STATUS_BAR_LAYER_HEIGHT, 0, 0, 0));

  this->menu.emplace(*this, menuBounds);
  layer_add_child(window_layer, this->menu->getLayer());

  // Sample data
  this->menu->addShoppingList(
      {.id = {.byte15 = 1}, .name = "Groceries", .numItems = 12});
  this->menu->addShoppingList(
      {.id = {.byte15 = 2}, .name = "Drugstore", .numItems = 4});
  this->menu->addShoppingList(
      {.id = {.byte15 = 3}, .name = "Hardware Store", .numItems = 7});
  this->menu->addShoppingList(
      {.id = {.byte15 = 4}, .name = "Bakery", .numItems = 2});
  this->menu->addShoppingList(
      {.id = {.byte15 = 5}, .name = "Birthday Party", .numItems = 15});

  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::onUnload() {
  this->menu.reset();
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}
