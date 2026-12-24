
#include "lists_menu.hpp"

#include <string>

ListsMenu::ListsMenu(PWindow &window, GRect bounds)
    : PMenuLayer(window, bounds) {
  // dark
  this->setNormalColors(GColorBlack, GColorRichBrilliantLavender);
  this->setHighlightColors(GColorRichBrilliantLavender, GColorImperialPurple);

  // // light
  // this->setNormalColors(GColorWhite, GColorImperialPurple);
  // this->setHighlightColors(GColorImperialPurple, GColorWhite);
}

void ListsMenu::addShoppingList(ShoppingList list) {
  this->shoppingLists.push_back(std::move(list));
  this->reloadData();
}

int16_t ListsMenu::getHeaderHeight(uint16_t sectionIndex) {
  return MENU_CELL_BASIC_HEADER_HEIGHT;
}

void ListsMenu::drawHeader(GContext *ctx, const Layer *cellLayer,
                           uint16_t sectionIndex) {
  menu_cell_basic_header_draw(ctx, cellLayer, "Shopping Lists");
}

uint16_t ListsMenu::getNumRows(uint16_t sectionIndex) {
  return this->shoppingLists.size();
}

void ListsMenu::drawRow(GContext *ctx, const Layer *cellLayer,
                        MenuIndex *cellIndex) {
  const ShoppingList &list = this->shoppingLists[cellIndex->row];

  const std::string subtitle = "Items: " + std::to_string(list.numItems);

  menu_cell_basic_draw(ctx, cellLayer, list.name.c_str(), subtitle.c_str(),
                       nullptr);
}

void ListsMenu::selectClick(MenuIndex *cellIndex) {
  const ShoppingList &list = this->shoppingLists[cellIndex->row];

  APP_LOG(APP_LOG_LEVEL_INFO, "Selected list: %s", list.name.c_str());
}
