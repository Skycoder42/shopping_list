#pragma once

#include <vector>

#include "../sdk/pebble.hpp"

#include "c/data/shopping_list.hpp"
#include "core/p_menu_layer.hpp"

class ListsMenu : public PMenuLayer {
public:
  explicit ListsMenu(PWindow &window, GRect bounds);

  void addShoppingList(ShoppingList list);

protected:
  int16_t getHeaderHeight(uint16_t sectionIndex) override;
  void drawHeader(GContext *ctx, const Layer *cellLayer,
                  uint16_t sectionIndex) override;

  uint16_t getNumRows(uint16_t sectionIndex) override;
  void drawRow(GContext *ctx, const Layer *cellLayer,
               MenuIndex *cellIndex) override;

  void selectClick(MenuIndex *cellIndex) override;

private:
  std::vector<ShoppingList> shoppingLists;
};
