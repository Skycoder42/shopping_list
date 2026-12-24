#pragma once

#include <string>
#include <vector>

#include "c/ui/core/p_window.hpp"

struct ShoppingList {
  std::string name;
};

class ListsOverview : public PWindow {
public:
  ListsOverview();

protected:
  void onLoad() override;
  void onUnload() override;

  void onAppear() override;

private:
  std::vector<ShoppingList> shoppingLists;

  TextLayer *timeLayer;
};
