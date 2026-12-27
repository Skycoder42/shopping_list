#include "lists_overview.hpp"

#include "colors.hpp"
#include "lists_menu.hpp"

ListsOverview::ListsOverview() {
  setBackgroundColor(GColorBlack);
}

void ListsOverview::onLoad() {
  auto &windowLayer = this->getRootLayer();
  const auto windowBounds = windowLayer.getBounds();

  // create the default status bar
  auto &statusBar = windowLayer.createChild<PStatusBarLayer>();
  statusBar.setColors(Colors::background, Colors::onBackground);
  statusBar.setSeparatorMode(StatusBarLayerSeparatorModeDotted);

  // add the loading icon to it
  const int16_t iconOffset = windowBounds.size.w - STATUS_BAR_LAYER_HEIGHT;
  const auto iconFrame =
      GRect(iconOffset, 0, STATUS_BAR_LAYER_HEIGHT, STATUS_BAR_LAYER_HEIGHT);

  auto &loadingIcon = statusBar.createChild<PBitmapLayer>(iconFrame);
  loadingIcon.setCompositingMode(GCompOpSet);
  loadingIcon.setAlignment(GAlignCenter);
  loadingIcon.setBitmap(PBitmap::createWithResource(RESOURCE_ID_ICON_LOADING));

  const auto menuFrame =
      grect_inset(windowBounds, GEdgeInsets4(STATUS_BAR_LAYER_HEIGHT, 0, 0, 0));
  auto &menu = windowLayer.createChild<ListsMenu>(*this, menuFrame);

  // Sample data
  menu.addShoppingList(
      {.id = {.byte15 = 1}, .name = "Groceries", .numItems = 12});
  menu.addShoppingList(
      {.id = {.byte15 = 2}, .name = "Drugstore", .numItems = 4});
  menu.addShoppingList(
      {.id = {.byte15 = 3}, .name = "Hardware Store", .numItems = 7});
  menu.addShoppingList({.id = {.byte15 = 4}, .name = "Bakery", .numItems = 2});
  menu.addShoppingList(
      {.id = {.byte15 = 5}, .name = "Birthday Party", .numItems = 15});

  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window created");
}

void ListsOverview::onUnload() {
  APP_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, "Overview window destroyed");
}
